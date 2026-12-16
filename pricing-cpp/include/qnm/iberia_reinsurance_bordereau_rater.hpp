// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance bordereau inputs as supplied by the quoting front ends.
struct IberiaReinsuranceBordereauInput {
    std::string bordereau_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    int line_count{};
    std::string broker_ref{};
    double net_amount{};
    std::string status_code{};
    double sum_insured{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string remarks{};
    std::string port_of_loading{};
    double gross_weight_kg{};
};

/// IberiaReinsuranceBordereauRater allocates iberia reinsurance bordereau for the nightly close.
class IberiaReinsuranceBordereauRater {
public:
    explicit IberiaReinsuranceBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceBordereauInput& in) const;
    double rateExcessByRoute(const IberiaReinsuranceBordereauInput& in) const;
    double rateLoadingByAge(const IberiaReinsuranceBordereauInput& in) const;
    double rateSurcharge(const IberiaReinsuranceBordereauInput& in) const;
    double rateCommission(const IberiaReinsuranceBordereauInput& in) const;
    double rateExcessByClass(const IberiaReinsuranceBordereauInput& in) const;
    double rateBrokerageForPeril(const IberiaReinsuranceBordereauInput& in) const;
    double rateReserveByRoute(const IberiaReinsuranceBordereauInput& in) const;
    double rateReserveByAge(const IberiaReinsuranceBordereauInput& in) const;
    double rateExcessByAge(const IberiaReinsuranceBordereauInput& in) const;
    double rateCommissionByRoute(const IberiaReinsuranceBordereauInput& in) const;
    double rateReserveForTerm(const IberiaReinsuranceBordereauInput& in) const;
    double rateDiscount(const IberiaReinsuranceBordereauInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
