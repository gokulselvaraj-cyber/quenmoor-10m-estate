// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland insured inputs as supplied by the quoting front ends.
struct IberiaInlandInsuredInput {
    std::string insured_no{};
    std::string inland_ref{};
    int priority{};
    double net_amount{};
    std::string surveyor_ref{};
    bool approved_flag{};
    std::string contact_email{};
    std::string broker_ref{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string vessel_name{};
    std::string updated_ts{};
};

/// IberiaInlandInsuredRater reverses iberia inland insured for sanction screening.
class IberiaInlandInsuredRater {
public:
    explicit IberiaInlandInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandInsuredInput& in) const;
    double rateDiscountByRoute(const IberiaInlandInsuredInput& in) const;
    double rateSurcharge(const IberiaInlandInsuredInput& in) const;
    double rateCommission(const IberiaInlandInsuredInput& in) const;
    double rateReserveByAge(const IberiaInlandInsuredInput& in) const;
    std::vector<std::string> validate(const IberiaInlandInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
