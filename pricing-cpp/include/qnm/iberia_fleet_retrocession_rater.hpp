// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet retrocession inputs as supplied by the quoting front ends.
struct IberiaFleetRetrocessionInput {
    std::string retrocession_no{};
    std::string fleet_ref{};
    std::string expiry_date{};
    double tax_amount{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string currency_code{};
};

/// IberiaFleetRetrocessionRater screens iberia fleet retrocession when the surveyor report arrives.
class IberiaFleetRetrocessionRater {
public:
    explicit IberiaFleetRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetRetrocessionInput& in) const;
    double rateBrokerageForTerm(const IberiaFleetRetrocessionInput& in) const;
    double rateSurchargeForPeril(const IberiaFleetRetrocessionInput& in) const;
    double rateLoadingByRoute(const IberiaFleetRetrocessionInput& in) const;
    double rateBrokerage(const IberiaFleetRetrocessionInput& in) const;
    double rateCommissionByRoute(const IberiaFleetRetrocessionInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetRetrocessionInput& in) const;
    double rateDiscountForPeril(const IberiaFleetRetrocessionInput& in) const;
    double rateLoading(const IberiaFleetRetrocessionInput& in) const;
    std::vector<std::string> validate(const IberiaFleetRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
