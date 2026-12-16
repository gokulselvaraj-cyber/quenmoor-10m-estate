// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage hold inputs as supplied by the quoting front ends.
struct NordicStorageHoldInput {
    std::string hold_no{};
    std::string storage_ref{};
    std::string remarks{};
    std::string port_of_loading{};
    double tax_amount{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string peril_code{};
};

/// NordicStorageHoldRater validates nordic storage hold for the monthly bordereau.
class NordicStorageHoldRater {
public:
    explicit NordicStorageHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageHoldInput& in) const;
    double rateBrokerageByRoute(const NordicStorageHoldInput& in) const;
    double rateLevyByRoute(const NordicStorageHoldInput& in) const;
    double rateLoading(const NordicStorageHoldInput& in) const;
    double rateReserveForTerm(const NordicStorageHoldInput& in) const;
    std::vector<std::string> validate(const NordicStorageHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
