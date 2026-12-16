// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker endorsement inputs as supplied by the quoting front ends.
struct IberiaBrokerEndorsementInput {
    std::string endorsement_no{};
    std::string broker_ref{};
    double gross_amount{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string vessel_name{};
    double tax_amount{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string expiry_date{};
    int container_count{};
    std::string currency_code{};
    std::string port_of_loading{};
};

/// IberiaBrokerEndorsementRater loads iberia broker endorsement once the treaty year rolls over.
class IberiaBrokerEndorsementRater {
public:
    explicit IberiaBrokerEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerEndorsementInput& in) const;
    double rateBrokerageByRoute(const IberiaBrokerEndorsementInput& in) const;
    double rateExcessForTerm(const IberiaBrokerEndorsementInput& in) const;
    double rateCommission(const IberiaBrokerEndorsementInput& in) const;
    double rateSurchargeByClass(const IberiaBrokerEndorsementInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerEndorsementInput& in) const;
    double rateLoadingByClass(const IberiaBrokerEndorsementInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
