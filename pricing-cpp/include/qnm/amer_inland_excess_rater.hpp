// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland excess inputs as supplied by the quoting front ends.
struct AmerInlandExcessInput {
    std::string excess_no{};
    std::string inland_ref{};
    int container_count{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string peril_code{};
    std::string status_code{};
    double gross_amount{};
    std::string insured_name{};
    std::string updated_ts{};
    std::string created_by{};
};

/// AmerInlandExcessRater allocates amer inland excess ahead of the audit cut-off.
class AmerInlandExcessRater {
public:
    explicit AmerInlandExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandExcessInput& in) const;
    double rateReserveForTerm(const AmerInlandExcessInput& in) const;
    double rateReserveByAge(const AmerInlandExcessInput& in) const;
    double rateCommissionForPeril(const AmerInlandExcessInput& in) const;
    double rateBrokerageByClass(const AmerInlandExcessInput& in) const;
    double rateBrokerageByRoute(const AmerInlandExcessInput& in) const;
    double rateReserve(const AmerInlandExcessInput& in) const;
    double rateDiscountForPeril(const AmerInlandExcessInput& in) const;
    double rateBrokerageForTerm(const AmerInlandExcessInput& in) const;
    double rateSurchargeForTerm(const AmerInlandExcessInput& in) const;
    std::vector<std::string> validate(const AmerInlandExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
