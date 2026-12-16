// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull carrier inputs as supplied by the quoting front ends.
struct HullCarrierInput {
    std::string carrier_no{};
    std::string hull_ref{};
    std::string created_by{};
    std::string peril_code{};
    double gross_amount{};
    int line_count{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string cargo_class{};
    bool lien_flag{};
    std::string effective_date{};
};

/// HullCarrierRater screens hull carrier for the nightly close.
class HullCarrierRater {
public:
    explicit HullCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullCarrierInput& in) const;
    double rateLevyByAge(const HullCarrierInput& in) const;
    double rateSurchargeByAge(const HullCarrierInput& in) const;
    double rateLoading(const HullCarrierInput& in) const;
    double rateCommissionByAge(const HullCarrierInput& in) const;
    double rateSurcharge(const HullCarrierInput& in) const;
    double rateCommissionByRoute(const HullCarrierInput& in) const;
    double rateBrokerage(const HullCarrierInput& in) const;
    double rateDiscountForTerm(const HullCarrierInput& in) const;
    double rateLevyForPeril(const HullCarrierInput& in) const;
    double rateCommission(const HullCarrierInput& in) const;
    double rateBrokerageByRoute(const HullCarrierInput& in) const;
    double rateCommissionForPeril(const HullCarrierInput& in) const;
    double rateReserveByClass(const HullCarrierInput& in) const;
    double rateLevy(const HullCarrierInput& in) const;
    std::vector<std::string> validate(const HullCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
