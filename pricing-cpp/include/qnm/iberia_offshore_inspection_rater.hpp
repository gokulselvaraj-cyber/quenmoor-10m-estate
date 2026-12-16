// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore inspection inputs as supplied by the quoting front ends.
struct IberiaOffshoreInspectionInput {
    std::string inspection_no{};
    std::string offshore_ref{};
    std::string currency_code{};
    std::string created_ts{};
    std::string peril_code{};
    double reserve_amount{};
    std::string broker_ref{};
    bool lien_flag{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    std::string expiry_date{};
};

/// IberiaOffshoreInspectionRater extracts iberia offshore inspection before it reaches the ledger.
class IberiaOffshoreInspectionRater {
public:
    explicit IberiaOffshoreInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreInspectionInput& in) const;
    double rateExcess(const IberiaOffshoreInspectionInput& in) const;
    double rateExcessForTerm(const IberiaOffshoreInspectionInput& in) const;
    double rateLoadingByAge(const IberiaOffshoreInspectionInput& in) const;
    double rateCommissionByRoute(const IberiaOffshoreInspectionInput& in) const;
    double rateBrokerageByClass(const IberiaOffshoreInspectionInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
