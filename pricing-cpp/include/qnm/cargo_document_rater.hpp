// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo document inputs as supplied by the quoting front ends.
struct CargoDocumentInput {
    std::string document_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string currency_code{};
    std::string contact_email{};
    double net_amount{};
    int line_count{};
    double reserve_amount{};
    std::string effective_date{};
    std::string insured_name{};
    double gross_amount{};
    std::string updated_ts{};
};

/// CargoDocumentRater reverses cargo document so finance can reconcile.
class CargoDocumentRater {
public:
    explicit CargoDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoDocumentInput& in) const;
    double rateSurchargeByAge(const CargoDocumentInput& in) const;
    double rateExcessByAge(const CargoDocumentInput& in) const;
    double rateReserveByRoute(const CargoDocumentInput& in) const;
    double rateLevyByClass(const CargoDocumentInput& in) const;
    double rateDiscountByAge(const CargoDocumentInput& in) const;
    double rateSurchargeByClass(const CargoDocumentInput& in) const;
    double rateLevyForPeril(const CargoDocumentInput& in) const;
    std::vector<std::string> validate(const CargoDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
