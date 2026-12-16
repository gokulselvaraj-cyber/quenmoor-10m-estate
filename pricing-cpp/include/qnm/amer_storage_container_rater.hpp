// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage container inputs as supplied by the quoting front ends.
struct AmerStorageContainerInput {
    std::string container_no{};
    std::string storage_ref{};
    double net_amount{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string treaty_ref{};
    int priority{};
    std::string updated_ts{};
    int container_count{};
};

/// AmerStorageContainerRater loads amer storage container for the claims handler queue.
class AmerStorageContainerRater {
public:
    explicit AmerStorageContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageContainerInput& in) const;
    double rateLevyForTerm(const AmerStorageContainerInput& in) const;
    double rateSurchargeByAge(const AmerStorageContainerInput& in) const;
    double rateReserveByClass(const AmerStorageContainerInput& in) const;
    double rateBrokerageByClass(const AmerStorageContainerInput& in) const;
    double rateReserveForTerm(const AmerStorageContainerInput& in) const;
    double rateBrokerageForPeril(const AmerStorageContainerInput& in) const;
    std::vector<std::string> validate(const AmerStorageContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
