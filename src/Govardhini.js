import { useState } from "react";
import { useNavigate } from "react-router-dom";

const initialState = {
  firstName: "",
  lastName: "",
  username: "",
  email: "",
  password: "",
  phone: "",
  countryCode: "+91",
  country: "",
  city: "",
  pan: "",
  aadhaar: ""
};

export default function FormPage() {
  const [form, setForm] = useState(initialState);
  const [showPwd, setShowPwd] = useState(false);
  const navigate = useNavigate();

  const errors = {
    firstName: !form.firstName,
    lastName: !form.lastName,
    username: !form.username,
    email: !/^\S+@\S+\.\S+$/.test(form.email),
    password: form.password.length < 6,
    phone: form.phone.length < 10,
    country: !form.country,
    city: !form.city,
    pan: !/^[A-Z]{5}[0-9]{4}[A-Z]$/.test(form.pan),
    aadhaar: !/^\d{12}$/.test(form.aadhaar)
  };

  const isValid = !Object.values(errors).some(Boolean);

  const handleChange = (e) =>
    setForm({ ...form, [e.target.name]: e.target.value });

  const handleSubmit = (e) => {
    e.preventDefault();
    if (isValid) navigate("/result", { state: form });
  };

  return (
    <form className="form" onSubmit={handleSubmit}>
      <h2>Registration Form</h2>

      {Object.keys(initialState).map(
        (field) =>
          field !== "countryCode" && (
            <div key={field}>
              <input
                type={field === "password" && !showPwd ? "password" : "text"}
                name={field}
                placeholder={field.toUpperCase()}
                value={form[field]}
                onChange={handleChange}
                className={errors[field] ? "error" : ""}
              />
              {errors[field] && <span>Invalid {field}</span>}
            </div>
          )
      )}

      <button type="button" onClick={() => setShowPwd(!showPwd)}>
        {showPwd ? "Hide" : "Show"} Password
      </button>

      <div className="phone">
        <input value={form.countryCode} disabled />
        <input
          name="phone"
          placeholder="Phone Number"
          value={form.phone}
          onChange={handleChange}
          className={errors.phone ? "error" : ""}
        />
      </div>

      <button disabled={!isValid}>Submit</button>
    </form>
  );
}
