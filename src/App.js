import { BrowserRouter, Routes, Route } from "react-router-dom";
import FormPage from "./FormPage";
import ResultPage from "./ResultPage";

export default function App() {
  return (
    <BrowserRouter>
      <Routes>
        <Route path="/" element={<FormPage />} />
        <Route path="/result" element={<ResultPage />} />
      </Routes>
    </BrowserRouter>
  );
}
