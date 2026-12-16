// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore recovery inputs as supplied by the quoting front ends.
struct ApacOffshoreRecoveryInput {
    std::string recovery_no{};
    std::string offshore_ref{};
    bool lien_flag{};
    int container_count{};
    double gross_weight_kg{};
    std::string settlement_date{};
    int quantity{};
    double gross_amount{};
    std::string updated_ts{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string insured_name{};
};

/// ApacOffshoreRecoveryRater loads apac offshore recovery so finance can reconcile.
class ApacOffshoreRecoveryRater {
public:
    explicit ApacOffshoreRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreRecoveryInput& in) const;
    double rateLoadingForTerm(const ApacOffshoreRecoveryInput& in) const;
    double rateCommissionByClass(const ApacOffshoreRecoveryInput& in) const;
    double rateReserveForPeril(const ApacOffshoreRecoveryInput& in) const;
    double rateBrokerageForPeril(const ApacOffshoreRecoveryInput& in) const;
    double rateBrokerageByClass(const ApacOffshoreRecoveryInput& in) const;
    double rateSurchargeForPeril(const ApacOffshoreRecoveryInput& in) const;
    double rateLoadingForPeril(const ApacOffshoreRecoveryInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
