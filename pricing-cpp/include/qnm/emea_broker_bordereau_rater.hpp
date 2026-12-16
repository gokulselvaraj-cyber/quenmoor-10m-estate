// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker bordereau inputs as supplied by the quoting front ends.
struct EmeaBrokerBordereauInput {
    std::string bordereau_no{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    double sum_insured{};
    int line_count{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string settlement_date{};
    std::string updated_ts{};
};

/// EmeaBrokerBordereauRater reverses emea broker bordereau when the surveyor report arrives.
class EmeaBrokerBordereauRater {
public:
    explicit EmeaBrokerBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerBordereauInput& in) const;
    double rateCommissionByClass(const EmeaBrokerBordereauInput& in) const;
    double rateSurchargeByRoute(const EmeaBrokerBordereauInput& in) const;
    double rateDiscountByRoute(const EmeaBrokerBordereauInput& in) const;
    double rateDiscountByClass(const EmeaBrokerBordereauInput& in) const;
    double rateLevyByClass(const EmeaBrokerBordereauInput& in) const;
    double rateExcessForTerm(const EmeaBrokerBordereauInput& in) const;
    double rateBrokerage(const EmeaBrokerBordereauInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerBordereauInput& in) const;
    double rateCommissionByRoute(const EmeaBrokerBordereauInput& in) const;
    double rateCommissionByAge(const EmeaBrokerBordereauInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
