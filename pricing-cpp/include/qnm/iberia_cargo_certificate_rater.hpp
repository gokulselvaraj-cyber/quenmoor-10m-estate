// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo certificate inputs as supplied by the quoting front ends.
struct IberiaCargoCertificateInput {
    std::string certificate_no{};
    std::string cargo_ref{};
    double net_amount{};
    std::string vessel_name{};
    std::string expiry_date{};
    std::string country_code{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string effective_date{};
    std::string created_ts{};
    std::string remarks{};
    std::string cargo_class{};
    std::string updated_ts{};
};

/// IberiaCargoCertificateRater loads iberia cargo certificate for the quarter-end accrual.
class IberiaCargoCertificateRater {
public:
    explicit IberiaCargoCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoCertificateInput& in) const;
    double rateBrokerage(const IberiaCargoCertificateInput& in) const;
    double rateCommissionByAge(const IberiaCargoCertificateInput& in) const;
    double rateLoadingByAge(const IberiaCargoCertificateInput& in) const;
    double rateDiscountForTerm(const IberiaCargoCertificateInput& in) const;
    std::vector<std::string> validate(const IberiaCargoCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
