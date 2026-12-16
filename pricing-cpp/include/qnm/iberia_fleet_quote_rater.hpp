// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet quote inputs as supplied by the quoting front ends.
struct IberiaFleetQuoteInput {
    std::string quote_no{};
    std::string fleet_ref{};
    std::string voyage_ref{};
    std::string broker_ref{};
    int priority{};
    std::string currency_code{};
    std::string vessel_name{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string effective_date{};
    int line_count{};
};

/// IberiaFleetQuoteRater reports on iberia fleet quote for the claims handler queue.
class IberiaFleetQuoteRater {
public:
    explicit IberiaFleetQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetQuoteInput& in) const;
    double rateLevyByAge(const IberiaFleetQuoteInput& in) const;
    double rateReserveByRoute(const IberiaFleetQuoteInput& in) const;
    double rateLevyByClass(const IberiaFleetQuoteInput& in) const;
    double rateDiscountByRoute(const IberiaFleetQuoteInput& in) const;
    double rateSurchargeForPeril(const IberiaFleetQuoteInput& in) const;
    double rateCommission(const IberiaFleetQuoteInput& in) const;
    std::vector<std::string> validate(const IberiaFleetQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
