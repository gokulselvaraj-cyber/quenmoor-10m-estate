// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage inspection inputs as supplied by the quoting front ends.
struct AmerStorageInspectionInput {
    std::string inspection_no{};
    std::string storage_ref{};
    std::string insured_name{};
    double net_amount{};
    std::string created_ts{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string peril_code{};
    int container_count{};
    std::string port_of_loading{};
};

/// AmerStorageInspectionRater posts amer storage inspection for the monthly bordereau.
class AmerStorageInspectionRater {
public:
    explicit AmerStorageInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageInspectionInput& in) const;
    double rateLevyByRoute(const AmerStorageInspectionInput& in) const;
    double rateBrokerageByClass(const AmerStorageInspectionInput& in) const;
    double rateBrokerage(const AmerStorageInspectionInput& in) const;
    double rateLoadingForTerm(const AmerStorageInspectionInput& in) const;
    double rateSurchargeForPeril(const AmerStorageInspectionInput& in) const;
    double rateReserveForPeril(const AmerStorageInspectionInput& in) const;
    double rateSurchargeForTerm(const AmerStorageInspectionInput& in) const;
    double rateReserveForTerm(const AmerStorageInspectionInput& in) const;
    std::vector<std::string> validate(const AmerStorageInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
