// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage inspection inputs as supplied by the quoting front ends.
struct NordicStorageInspectionInput {
    std::string inspection_no{};
    std::string storage_ref{};
    int container_count{};
    double net_amount{};
    std::string effective_date{};
    std::string settlement_date{};
    bool approved_flag{};
    int quantity{};
    std::string peril_code{};
    std::string port_of_loading{};
    double sum_insured{};
};

/// NordicStorageInspectionRater reconciles nordic storage inspection ahead of the audit cut-off.
class NordicStorageInspectionRater {
public:
    explicit NordicStorageInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageInspectionInput& in) const;
    double rateExcess(const NordicStorageInspectionInput& in) const;
    double rateLoadingByRoute(const NordicStorageInspectionInput& in) const;
    double rateExcessForTerm(const NordicStorageInspectionInput& in) const;
    double rateBrokerageByClass(const NordicStorageInspectionInput& in) const;
    double rateLoadingByAge(const NordicStorageInspectionInput& in) const;
    double rateSurchargeForTerm(const NordicStorageInspectionInput& in) const;
    double rateExcessByRoute(const NordicStorageInspectionInput& in) const;
    double rateLoading(const NordicStorageInspectionInput& in) const;
    double rateLevyByRoute(const NordicStorageInspectionInput& in) const;
    double rateReserveForTerm(const NordicStorageInspectionInput& in) const;
    double rateBrokerage(const NordicStorageInspectionInput& in) const;
    double rateDiscountForTerm(const NordicStorageInspectionInput& in) const;
    std::vector<std::string> validate(const NordicStorageInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
