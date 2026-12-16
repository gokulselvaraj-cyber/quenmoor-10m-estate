// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland exposure inputs as supplied by the quoting front ends.
struct ApacInlandExposureInput {
    std::string exposure_no{};
    std::string inland_ref{};
    int container_count{};
    std::string currency_code{};
    std::string contact_email{};
    std::string created_by{};
    bool cancelled_flag{};
    double deductible_amount{};
    double reserve_amount{};
};

/// ApacInlandExposureRater approves apac inland exposure when the surveyor report arrives.
class ApacInlandExposureRater {
public:
    explicit ApacInlandExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandExposureInput& in) const;
    double rateLevyByAge(const ApacInlandExposureInput& in) const;
    double rateLevyForTerm(const ApacInlandExposureInput& in) const;
    double rateReserveByRoute(const ApacInlandExposureInput& in) const;
    double rateDiscountByClass(const ApacInlandExposureInput& in) const;
    double rateExcessForPeril(const ApacInlandExposureInput& in) const;
    double rateDiscountForPeril(const ApacInlandExposureInput& in) const;
    double rateSurchargeByRoute(const ApacInlandExposureInput& in) const;
    double rateExcessByClass(const ApacInlandExposureInput& in) const;
    double rateDiscountForTerm(const ApacInlandExposureInput& in) const;
    double rateSurchargeByClass(const ApacInlandExposureInput& in) const;
    double rateLevyForPeril(const ApacInlandExposureInput& in) const;
    double rateLevy(const ApacInlandExposureInput& in) const;
    double rateLoadingByClass(const ApacInlandExposureInput& in) const;
    double rateCommissionByClass(const ApacInlandExposureInput& in) const;
    std::vector<std::string> validate(const ApacInlandExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
