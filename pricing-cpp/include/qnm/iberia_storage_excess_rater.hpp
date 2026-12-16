// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage excess inputs as supplied by the quoting front ends.
struct IberiaStorageExcessInput {
    std::string excess_no{};
    std::string storage_ref{};
    std::string peril_code{};
    std::string port_of_loading{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string updated_ts{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string surveyor_ref{};
};

/// IberiaStorageExcessRater validates iberia storage excess so finance can reconcile.
class IberiaStorageExcessRater {
public:
    explicit IberiaStorageExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageExcessInput& in) const;
    double rateBrokerageByClass(const IberiaStorageExcessInput& in) const;
    double rateBrokerageForPeril(const IberiaStorageExcessInput& in) const;
    double rateExcessForTerm(const IberiaStorageExcessInput& in) const;
    double rateBrokerageForTerm(const IberiaStorageExcessInput& in) const;
    double rateLoadingForPeril(const IberiaStorageExcessInput& in) const;
    double rateReserve(const IberiaStorageExcessInput& in) const;
    double rateLoadingByRoute(const IberiaStorageExcessInput& in) const;
    double rateBrokerageByAge(const IberiaStorageExcessInput& in) const;
    double rateReserveForPeril(const IberiaStorageExcessInput& in) const;
    double rateCommissionForTerm(const IberiaStorageExcessInput& in) const;
    std::vector<std::string> validate(const IberiaStorageExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
