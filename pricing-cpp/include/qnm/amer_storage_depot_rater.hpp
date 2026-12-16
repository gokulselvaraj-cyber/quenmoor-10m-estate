// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage depot inputs as supplied by the quoting front ends.
struct AmerStorageDepotInput {
    std::string depot_no{};
    std::string storage_ref{};
    int container_count{};
    double deductible_amount{};
    std::string created_by{};
    std::string peril_code{};
    std::string created_ts{};
    std::string contact_email{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string status_code{};
    bool cancelled_flag{};
};

/// AmerStorageDepotRater reconciles amer storage depot for the quarter-end accrual.
class AmerStorageDepotRater {
public:
    explicit AmerStorageDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageDepotInput& in) const;
    double rateExcess(const AmerStorageDepotInput& in) const;
    double rateDiscountForTerm(const AmerStorageDepotInput& in) const;
    double rateCommissionForPeril(const AmerStorageDepotInput& in) const;
    double rateBrokerageByClass(const AmerStorageDepotInput& in) const;
    double rateCommissionByRoute(const AmerStorageDepotInput& in) const;
    double rateBrokerageForPeril(const AmerStorageDepotInput& in) const;
    double rateSurchargeForTerm(const AmerStorageDepotInput& in) const;
    double rateLoadingByRoute(const AmerStorageDepotInput& in) const;
    double rateExcessForTerm(const AmerStorageDepotInput& in) const;
    double rateLoadingForTerm(const AmerStorageDepotInput& in) const;
    double rateSurcharge(const AmerStorageDepotInput& in) const;
    double rateLoadingByAge(const AmerStorageDepotInput& in) const;
    double rateCommissionByAge(const AmerStorageDepotInput& in) const;
    double rateReserveForPeril(const AmerStorageDepotInput& in) const;
    std::vector<std::string> validate(const AmerStorageDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
