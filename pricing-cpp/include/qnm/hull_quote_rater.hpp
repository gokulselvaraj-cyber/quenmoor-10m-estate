// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull quote inputs as supplied by the quoting front ends.
struct HullQuoteInput {
    std::string quote_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    double rate_pct{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string status_code{};
    double tax_amount{};
    std::string vessel_name{};
};

/// HullQuoteRater approves hull quote when the vessel changes flag.
class HullQuoteRater {
public:
    explicit HullQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullQuoteInput& in) const;
    double rateBrokerageForPeril(const HullQuoteInput& in) const;
    double rateReserveByRoute(const HullQuoteInput& in) const;
    double rateBrokerageByAge(const HullQuoteInput& in) const;
    double rateLoadingByAge(const HullQuoteInput& in) const;
    double rateLoadingByClass(const HullQuoteInput& in) const;
    double rateSurchargeByRoute(const HullQuoteInput& in) const;
    double rateDiscountByRoute(const HullQuoteInput& in) const;
    double rateExcessByAge(const HullQuoteInput& in) const;
    double rateBrokerage(const HullQuoteInput& in) const;
    double rateExcessByRoute(const HullQuoteInput& in) const;
    double rateDiscountByAge(const HullQuoteInput& in) const;
    std::vector<std::string> validate(const HullQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
