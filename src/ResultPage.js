import { useLocation } from "react-router-dom";

export default function ResultPage() {
  const { state } = useLocation();

  return (
    <div style={{ padding: 20 }}>
      <h2>Submitted Details</h2>
      {Object.entries(state).map(([key, value]) => (
        <p key={key}>
          <strong>{key}:</strong> {value}
        </p>
      ))}
    </div>
  );
}
