// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet carrier inputs as supplied by the quoting front ends.
struct IberiaFleetCarrierInput {
    std::string carrier_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    std::string peril_code{};
    std::string treaty_ref{};
    int quantity{};
    std::string expiry_date{};
    std::string currency_code{};
    bool lien_flag{};
    double net_amount{};
    int line_count{};
    std::string vessel_name{};
    std::string effective_date{};
    double deductible_amount{};
};

/// IberiaFleetCarrierRater validates iberia fleet carrier for the claims handler queue.
class IberiaFleetCarrierRater {
public:
    explicit IberiaFleetCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetCarrierInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetCarrierInput& in) const;
    double rateDiscountByAge(const IberiaFleetCarrierInput& in) const;
    double rateExcess(const IberiaFleetCarrierInput& in) const;
    double rateExcessForTerm(const IberiaFleetCarrierInput& in) const;
    double rateLoadingByRoute(const IberiaFleetCarrierInput& in) const;
    double rateReserveByClass(const IberiaFleetCarrierInput& in) const;
    double rateReserveForTerm(const IberiaFleetCarrierInput& in) const;
    double rateExcessByRoute(const IberiaFleetCarrierInput& in) const;
    double rateReserveForPeril(const IberiaFleetCarrierInput& in) const;
    double rateLevyForTerm(const IberiaFleetCarrierInput& in) const;
    double rateLoading(const IberiaFleetCarrierInput& in) const;
    std::vector<std::string> validate(const IberiaFleetCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
