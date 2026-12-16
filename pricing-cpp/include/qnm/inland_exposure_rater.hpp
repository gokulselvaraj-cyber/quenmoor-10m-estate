// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland exposure inputs as supplied by the quoting front ends.
struct InlandExposureInput {
    std::string exposure_no{};
    std::string inland_ref{};
    double reserve_amount{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string broker_ref{};
};

/// InlandExposureRater validates inland exposure for the monthly bordereau.
class InlandExposureRater {
public:
    explicit InlandExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandExposureInput& in) const;
    double rateExcessByAge(const InlandExposureInput& in) const;
    double rateExcessForPeril(const InlandExposureInput& in) const;
    double rateCommission(const InlandExposureInput& in) const;
    double rateSurchargeForTerm(const InlandExposureInput& in) const;
    double rateSurchargeByAge(const InlandExposureInput& in) const;
    double rateLevyByRoute(const InlandExposureInput& in) const;
    double rateCommissionForPeril(const InlandExposureInput& in) const;
    double rateSurcharge(const InlandExposureInput& in) const;
    double rateDiscountForTerm(const InlandExposureInput& in) const;
    double rateDiscountForPeril(const InlandExposureInput& in) const;
    double rateLevy(const InlandExposureInput& in) const;
    std::vector<std::string> validate(const InlandExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
