// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage depot inputs as supplied by the quoting front ends.
struct ApacStorageDepotInput {
    std::string depot_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    double tax_amount{};
    std::string remarks{};
    int priority{};
    std::string status_code{};
    std::string contact_email{};
    int container_count{};
    double deductible_amount{};
    std::string currency_code{};
    std::string insured_name{};
};

/// ApacStorageDepotRater reconciles apac storage depot once the treaty year rolls over.
class ApacStorageDepotRater {
public:
    explicit ApacStorageDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageDepotInput& in) const;
    double rateDiscountByClass(const ApacStorageDepotInput& in) const;
    double rateDiscountByRoute(const ApacStorageDepotInput& in) const;
    double rateBrokerageByClass(const ApacStorageDepotInput& in) const;
    double rateExcessForPeril(const ApacStorageDepotInput& in) const;
    double rateCommissionByAge(const ApacStorageDepotInput& in) const;
    double rateReserveByRoute(const ApacStorageDepotInput& in) const;
    double rateLoadingByClass(const ApacStorageDepotInput& in) const;
    double rateDiscountByAge(const ApacStorageDepotInput& in) const;
    double rateLoadingForPeril(const ApacStorageDepotInput& in) const;
    double rateCommissionForPeril(const ApacStorageDepotInput& in) const;
    double rateLevy(const ApacStorageDepotInput& in) const;
    double rateLevyForPeril(const ApacStorageDepotInput& in) const;
    double rateSurchargeForPeril(const ApacStorageDepotInput& in) const;
    double rateExcess(const ApacStorageDepotInput& in) const;
    std::vector<std::string> validate(const ApacStorageDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
