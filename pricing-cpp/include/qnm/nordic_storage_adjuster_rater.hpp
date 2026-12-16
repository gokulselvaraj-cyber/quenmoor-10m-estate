// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage adjuster inputs as supplied by the quoting front ends.
struct NordicStorageAdjusterInput {
    std::string adjuster_no{};
    std::string storage_ref{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string created_by{};
    std::string status_code{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string voyage_ref{};
};

/// NordicStorageAdjusterRater flags nordic storage adjuster for sanction screening.
class NordicStorageAdjusterRater {
public:
    explicit NordicStorageAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageAdjusterInput& in) const;
    double rateReserve(const NordicStorageAdjusterInput& in) const;
    double rateBrokerageByAge(const NordicStorageAdjusterInput& in) const;
    double rateLevyByRoute(const NordicStorageAdjusterInput& in) const;
    double rateReserveByClass(const NordicStorageAdjusterInput& in) const;
    double rateSurchargeByRoute(const NordicStorageAdjusterInput& in) const;
    double rateExcessByAge(const NordicStorageAdjusterInput& in) const;
    double rateExcess(const NordicStorageAdjusterInput& in) const;
    std::vector<std::string> validate(const NordicStorageAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
