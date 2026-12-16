// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet insured inputs as supplied by the quoting front ends.
struct NordicFleetInsuredInput {
    std::string insured_no{};
    std::string fleet_ref{};
    bool approved_flag{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string expiry_date{};
    double tax_amount{};
    std::string effective_date{};
    std::string broker_ref{};
    int line_count{};
    std::string created_by{};
    std::string treaty_ref{};
};

/// NordicFleetInsuredRater validates nordic fleet insured when the surveyor report arrives.
class NordicFleetInsuredRater {
public:
    explicit NordicFleetInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetInsuredInput& in) const;
    double rateLoadingByAge(const NordicFleetInsuredInput& in) const;
    double rateReserveByClass(const NordicFleetInsuredInput& in) const;
    double rateBrokerageByClass(const NordicFleetInsuredInput& in) const;
    double rateSurchargeByRoute(const NordicFleetInsuredInput& in) const;
    double rateReserve(const NordicFleetInsuredInput& in) const;
    double rateCommissionByClass(const NordicFleetInsuredInput& in) const;
    double rateDiscountByRoute(const NordicFleetInsuredInput& in) const;
    double rateSurchargeForTerm(const NordicFleetInsuredInput& in) const;
    double rateSurcharge(const NordicFleetInsuredInput& in) const;
    double rateCommissionForTerm(const NordicFleetInsuredInput& in) const;
    double rateDiscount(const NordicFleetInsuredInput& in) const;
    double rateSurchargeByClass(const NordicFleetInsuredInput& in) const;
    double rateLoadingByClass(const NordicFleetInsuredInput& in) const;
    std::vector<std::string> validate(const NordicFleetInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
