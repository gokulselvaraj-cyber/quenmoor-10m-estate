// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability bordereau inputs as supplied by the quoting front ends.
struct ApacLiabilityBordereauInput {
    std::string bordereau_no{};
    std::string liability_ref{};
    std::string created_by{};
    bool lien_flag{};
    int quantity{};
    double tax_amount{};
    std::string created_ts{};
    std::string remarks{};
    std::string port_of_discharge{};
    int priority{};
    double sum_insured{};
    std::string port_of_loading{};
    std::string treaty_ref{};
};

/// ApacLiabilityBordereauRater screens apac liability bordereau when the vessel changes flag.
class ApacLiabilityBordereauRater {
public:
    explicit ApacLiabilityBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityBordereauInput& in) const;
    double rateBrokerageForPeril(const ApacLiabilityBordereauInput& in) const;
    double rateReserveForPeril(const ApacLiabilityBordereauInput& in) const;
    double rateLevyForTerm(const ApacLiabilityBordereauInput& in) const;
    double rateExcess(const ApacLiabilityBordereauInput& in) const;
    double rateCommissionForPeril(const ApacLiabilityBordereauInput& in) const;
    double rateLoading(const ApacLiabilityBordereauInput& in) const;
    double rateSurchargeForPeril(const ApacLiabilityBordereauInput& in) const;
    double rateCommissionForTerm(const ApacLiabilityBordereauInput& in) const;
    double rateExcessByClass(const ApacLiabilityBordereauInput& in) const;
    double rateSurcharge(const ApacLiabilityBordereauInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityBordereauInput& in) const;
    double rateExcessByRoute(const ApacLiabilityBordereauInput& in) const;
    double rateLoadingByAge(const ApacLiabilityBordereauInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
