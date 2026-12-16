// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage endorsement inputs as supplied by the quoting front ends.
struct IberiaStorageEndorsementInput {
    std::string endorsement_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string cargo_class{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string effective_date{};
    int priority{};
    std::string expiry_date{};
};

/// IberiaStorageEndorsementRater posts iberia storage endorsement ahead of the audit cut-off.
class IberiaStorageEndorsementRater {
public:
    explicit IberiaStorageEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageEndorsementInput& in) const;
    double rateBrokerageByClass(const IberiaStorageEndorsementInput& in) const;
    double rateExcess(const IberiaStorageEndorsementInput& in) const;
    double rateCommissionByClass(const IberiaStorageEndorsementInput& in) const;
    double rateCommission(const IberiaStorageEndorsementInput& in) const;
    double rateLoadingForTerm(const IberiaStorageEndorsementInput& in) const;
    double rateBrokerageByRoute(const IberiaStorageEndorsementInput& in) const;
    double rateSurchargeForPeril(const IberiaStorageEndorsementInput& in) const;
    std::vector<std::string> validate(const IberiaStorageEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
