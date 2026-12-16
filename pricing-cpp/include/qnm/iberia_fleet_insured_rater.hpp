// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet insured inputs as supplied by the quoting front ends.
struct IberiaFleetInsuredInput {
    std::string insured_no{};
    std::string fleet_ref{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string cargo_class{};
    std::string country_code{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string expiry_date{};
};

/// IberiaFleetInsuredRater enriches iberia fleet insured for the nightly close.
class IberiaFleetInsuredRater {
public:
    explicit IberiaFleetInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetInsuredInput& in) const;
    double rateBrokerageByAge(const IberiaFleetInsuredInput& in) const;
    double rateCommission(const IberiaFleetInsuredInput& in) const;
    double rateCommissionForTerm(const IberiaFleetInsuredInput& in) const;
    double rateLoadingForTerm(const IberiaFleetInsuredInput& in) const;
    double rateDiscountForTerm(const IberiaFleetInsuredInput& in) const;
    double rateCommissionForPeril(const IberiaFleetInsuredInput& in) const;
    std::vector<std::string> validate(const IberiaFleetInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
