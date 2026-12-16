// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo coverage inputs as supplied by the quoting front ends.
struct CargoCoverageInput {
    std::string coverage_no{};
    std::string cargo_ref{};
    std::string contact_email{};
    std::string vessel_name{};
    int container_count{};
    bool lien_flag{};
    std::string insured_name{};
    std::string remarks{};
    double gross_amount{};
    bool approved_flag{};
    std::string currency_code{};
    std::string created_by{};
    std::string expiry_date{};
};

/// CargoCoverageRater reconciles cargo coverage for the claims handler queue.
class CargoCoverageRater {
public:
    explicit CargoCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoCoverageInput& in) const;
    double rateSurchargeByAge(const CargoCoverageInput& in) const;
    double rateSurchargeByRoute(const CargoCoverageInput& in) const;
    double rateExcess(const CargoCoverageInput& in) const;
    double rateCommissionByRoute(const CargoCoverageInput& in) const;
    double rateReserveByClass(const CargoCoverageInput& in) const;
    double rateCommission(const CargoCoverageInput& in) const;
    double rateDiscountForTerm(const CargoCoverageInput& in) const;
    double rateDiscountByClass(const CargoCoverageInput& in) const;
    double rateLevyByRoute(const CargoCoverageInput& in) const;
    std::vector<std::string> validate(const CargoCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
