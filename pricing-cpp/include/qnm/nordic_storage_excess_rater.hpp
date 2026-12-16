// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage excess inputs as supplied by the quoting front ends.
struct NordicStorageExcessInput {
    std::string excess_no{};
    std::string storage_ref{};
    std::string expiry_date{};
    double gross_amount{};
    std::string vessel_name{};
    int container_count{};
    bool lien_flag{};
    std::string remarks{};
    double sum_insured{};
    int quantity{};
    std::string status_code{};
    std::string broker_ref{};
};

/// NordicStorageExcessRater screens nordic storage excess when the surveyor report arrives.
class NordicStorageExcessRater {
public:
    explicit NordicStorageExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageExcessInput& in) const;
    double rateCommissionForPeril(const NordicStorageExcessInput& in) const;
    double rateReserveByRoute(const NordicStorageExcessInput& in) const;
    double rateReserveByAge(const NordicStorageExcessInput& in) const;
    double rateBrokerageForTerm(const NordicStorageExcessInput& in) const;
    double rateExcess(const NordicStorageExcessInput& in) const;
    double rateLoadingForTerm(const NordicStorageExcessInput& in) const;
    double rateLoadingByClass(const NordicStorageExcessInput& in) const;
    double rateCommissionByRoute(const NordicStorageExcessInput& in) const;
    double rateDiscountForTerm(const NordicStorageExcessInput& in) const;
    std::vector<std::string> validate(const NordicStorageExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
