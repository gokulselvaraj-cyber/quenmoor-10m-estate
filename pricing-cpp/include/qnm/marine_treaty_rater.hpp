// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine treaty inputs as supplied by the quoting front ends.
struct MarineTreatyInput {
    std::string treaty_no{};
    std::string marine_ref{};
    std::string remarks{};
    int priority{};
    double net_amount{};
    double sum_insured{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string contact_email{};
    bool approved_flag{};
};

/// MarineTreatyRater reconciles marine treaty once the treaty year rolls over.
class MarineTreatyRater {
public:
    explicit MarineTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineTreatyInput& in) const;
    double rateLevyByRoute(const MarineTreatyInput& in) const;
    double rateSurcharge(const MarineTreatyInput& in) const;
    double rateBrokerage(const MarineTreatyInput& in) const;
    double rateReserveByClass(const MarineTreatyInput& in) const;
    double rateSurchargeByAge(const MarineTreatyInput& in) const;
    double rateLoadingByAge(const MarineTreatyInput& in) const;
    double rateLoadingByRoute(const MarineTreatyInput& in) const;
    double rateLoadingByClass(const MarineTreatyInput& in) const;
    double rateBrokerageForTerm(const MarineTreatyInput& in) const;
    std::vector<std::string> validate(const MarineTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
