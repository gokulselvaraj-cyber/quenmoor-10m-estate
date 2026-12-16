// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability cancellation inputs as supplied by the quoting front ends.
struct IberiaLiabilityCancellationInput {
    std::string cancellation_no{};
    std::string liability_ref{};
    std::string vessel_name{};
    double gross_amount{};
    std::string settlement_date{};
    std::string contact_email{};
    int container_count{};
    bool approved_flag{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string voyage_ref{};
};

/// IberiaLiabilityCancellationRater re-rates iberia liability cancellation once the treaty year rolls over.
class IberiaLiabilityCancellationRater {
public:
    explicit IberiaLiabilityCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityCancellationInput& in) const;
    double rateExcess(const IberiaLiabilityCancellationInput& in) const;
    double rateExcessForPeril(const IberiaLiabilityCancellationInput& in) const;
    double rateExcessByRoute(const IberiaLiabilityCancellationInput& in) const;
    double rateSurchargeByAge(const IberiaLiabilityCancellationInput& in) const;
    double rateCommissionForPeril(const IberiaLiabilityCancellationInput& in) const;
    double rateDiscountByClass(const IberiaLiabilityCancellationInput& in) const;
    double rateReserveForTerm(const IberiaLiabilityCancellationInput& in) const;
    double rateSurchargeByRoute(const IberiaLiabilityCancellationInput& in) const;
    double rateLevyByClass(const IberiaLiabilityCancellationInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
