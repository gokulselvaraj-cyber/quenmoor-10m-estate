// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland treaty inputs as supplied by the quoting front ends.
struct EmeaInlandTreatyInput {
    std::string treaty_no{};
    std::string inland_ref{};
    std::string status_code{};
    std::string country_code{};
    bool lien_flag{};
    std::string contact_email{};
    int quantity{};
    bool cancelled_flag{};
    std::string effective_date{};
    double deductible_amount{};
    std::string created_ts{};
    double net_amount{};
};

/// EmeaInlandTreatyRater screens emea inland treaty ahead of the audit cut-off.
class EmeaInlandTreatyRater {
public:
    explicit EmeaInlandTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandTreatyInput& in) const;
    double rateCommissionByRoute(const EmeaInlandTreatyInput& in) const;
    double rateBrokerageByRoute(const EmeaInlandTreatyInput& in) const;
    double rateSurchargeByRoute(const EmeaInlandTreatyInput& in) const;
    double rateSurchargeForPeril(const EmeaInlandTreatyInput& in) const;
    double rateReserveByRoute(const EmeaInlandTreatyInput& in) const;
    double rateReserve(const EmeaInlandTreatyInput& in) const;
    double rateLoadingByClass(const EmeaInlandTreatyInput& in) const;
    std::vector<std::string> validate(const EmeaInlandTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
