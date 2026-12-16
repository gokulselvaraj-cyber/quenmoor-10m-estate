// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine inspection inputs as supplied by the quoting front ends.
struct AmerMarineInspectionInput {
    std::string inspection_no{};
    std::string marine_ref{};
    std::string peril_code{};
    double net_amount{};
    std::string vessel_name{};
    int container_count{};
    std::string created_by{};
    std::string expiry_date{};
    std::string updated_ts{};
    int quantity{};
    bool approved_flag{};
};

/// AmerMarineInspectionRater reports on amer marine inspection for the nightly close.
class AmerMarineInspectionRater {
public:
    explicit AmerMarineInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineInspectionInput& in) const;
    double rateBrokerageByClass(const AmerMarineInspectionInput& in) const;
    double rateReserveForPeril(const AmerMarineInspectionInput& in) const;
    double rateBrokerageByAge(const AmerMarineInspectionInput& in) const;
    double rateLoadingByRoute(const AmerMarineInspectionInput& in) const;
    double rateCommissionForTerm(const AmerMarineInspectionInput& in) const;
    std::vector<std::string> validate(const AmerMarineInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
