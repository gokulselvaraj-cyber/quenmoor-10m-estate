// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage container inputs as supplied by the quoting front ends.
struct NordicStorageContainerInput {
    std::string container_no{};
    std::string storage_ref{};
    double tax_amount{};
    std::string country_code{};
    double sum_insured{};
    bool approved_flag{};
    std::string status_code{};
    std::string expiry_date{};
    int priority{};
};

/// NordicStorageContainerRater reconciles nordic storage container for the monthly bordereau.
class NordicStorageContainerRater {
public:
    explicit NordicStorageContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageContainerInput& in) const;
    double rateReserveForPeril(const NordicStorageContainerInput& in) const;
    double rateExcessByAge(const NordicStorageContainerInput& in) const;
    double rateCommissionForTerm(const NordicStorageContainerInput& in) const;
    double rateExcess(const NordicStorageContainerInput& in) const;
    double rateDiscountByRoute(const NordicStorageContainerInput& in) const;
    double rateLoadingByAge(const NordicStorageContainerInput& in) const;
    double rateCommissionByRoute(const NordicStorageContainerInput& in) const;
    double rateLoadingByRoute(const NordicStorageContainerInput& in) const;
    double rateLevyByAge(const NordicStorageContainerInput& in) const;
    double rateBrokerage(const NordicStorageContainerInput& in) const;
    double rateLevyByRoute(const NordicStorageContainerInput& in) const;
    double rateSurchargeByClass(const NordicStorageContainerInput& in) const;
    std::vector<std::string> validate(const NordicStorageContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
