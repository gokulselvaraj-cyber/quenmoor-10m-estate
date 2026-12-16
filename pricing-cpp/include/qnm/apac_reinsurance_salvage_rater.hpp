// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance salvage inputs as supplied by the quoting front ends.
struct ApacReinsuranceSalvageInput {
    std::string salvage_no{};
    std::string reinsurance_ref{};
    bool cancelled_flag{};
    std::string status_code{};
    double net_amount{};
    std::string remarks{};
    bool approved_flag{};
    double sum_insured{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string cargo_class{};
    bool lien_flag{};
};

/// ApacReinsuranceSalvageRater posts apac reinsurance salvage when the vessel changes flag.
class ApacReinsuranceSalvageRater {
public:
    explicit ApacReinsuranceSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceSalvageInput& in) const;
    double rateLoadingByAge(const ApacReinsuranceSalvageInput& in) const;
    double rateCommissionByRoute(const ApacReinsuranceSalvageInput& in) const;
    double rateReserveByAge(const ApacReinsuranceSalvageInput& in) const;
    double rateSurchargeByRoute(const ApacReinsuranceSalvageInput& in) const;
    double rateBrokerageForPeril(const ApacReinsuranceSalvageInput& in) const;
    double rateLoadingByRoute(const ApacReinsuranceSalvageInput& in) const;
    double rateDiscountByClass(const ApacReinsuranceSalvageInput& in) const;
    double rateCommissionByAge(const ApacReinsuranceSalvageInput& in) const;
    double rateLoadingByClass(const ApacReinsuranceSalvageInput& in) const;
    double rateLoading(const ApacReinsuranceSalvageInput& in) const;
    double rateBrokerageByAge(const ApacReinsuranceSalvageInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
