// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage inspection inputs as supplied by the quoting front ends.
struct ApacStorageInspectionInput {
    std::string inspection_no{};
    std::string storage_ref{};
    int container_count{};
    int quantity{};
    std::string vessel_name{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string remarks{};
    int line_count{};
    int priority{};
    std::string currency_code{};
    bool cancelled_flag{};
};

/// ApacStorageInspectionRater re-rates apac storage inspection for the monthly bordereau.
class ApacStorageInspectionRater {
public:
    explicit ApacStorageInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageInspectionInput& in) const;
    double rateCommissionByClass(const ApacStorageInspectionInput& in) const;
    double rateCommissionForTerm(const ApacStorageInspectionInput& in) const;
    double rateReserveByClass(const ApacStorageInspectionInput& in) const;
    double rateReserveByRoute(const ApacStorageInspectionInput& in) const;
    double rateBrokerage(const ApacStorageInspectionInput& in) const;
    double rateCommission(const ApacStorageInspectionInput& in) const;
    double rateReserveForTerm(const ApacStorageInspectionInput& in) const;
    double rateLevyForTerm(const ApacStorageInspectionInput& in) const;
    double rateExcessForTerm(const ApacStorageInspectionInput& in) const;
    double rateLoadingByRoute(const ApacStorageInspectionInput& in) const;
    double rateBrokerageForTerm(const ApacStorageInspectionInput& in) const;
    double rateReserveByAge(const ApacStorageInspectionInput& in) const;
    double rateBrokerageForPeril(const ApacStorageInspectionInput& in) const;
    std::vector<std::string> validate(const ApacStorageInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
