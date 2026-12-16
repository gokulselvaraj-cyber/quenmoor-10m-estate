// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance port inputs as supplied by the quoting front ends.
struct IberiaReinsurancePortInput {
    std::string port_no{};
    std::string reinsurance_ref{};
    std::string peril_code{};
    bool lien_flag{};
    std::string updated_ts{};
    int priority{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string cargo_class{};
    std::string created_by{};
    std::string created_ts{};
    double sum_insured{};
};

/// IberiaReinsurancePortRater approves iberia reinsurance port for sanction screening.
class IberiaReinsurancePortRater {
public:
    explicit IberiaReinsurancePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsurancePortInput& in) const;
    double rateCommissionByAge(const IberiaReinsurancePortInput& in) const;
    double rateReserve(const IberiaReinsurancePortInput& in) const;
    double rateBrokerageByAge(const IberiaReinsurancePortInput& in) const;
    double rateDiscount(const IberiaReinsurancePortInput& in) const;
    double rateLevyByRoute(const IberiaReinsurancePortInput& in) const;
    double rateCommissionForTerm(const IberiaReinsurancePortInput& in) const;
    double rateCommissionByClass(const IberiaReinsurancePortInput& in) const;
    double rateLoadingByAge(const IberiaReinsurancePortInput& in) const;
    double rateLevyForPeril(const IberiaReinsurancePortInput& in) const;
    double rateLoadingByClass(const IberiaReinsurancePortInput& in) const;
    double rateCommissionForPeril(const IberiaReinsurancePortInput& in) const;
    double rateLoadingForPeril(const IberiaReinsurancePortInput& in) const;
    std::vector<std::string> validate(const IberiaReinsurancePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
