// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine treaty inputs as supplied by the quoting front ends.
struct ApacMarineTreatyInput {
    std::string treaty_no{};
    std::string marine_ref{};
    std::string country_code{};
    std::string peril_code{};
    std::string currency_code{};
    std::string status_code{};
    double reserve_amount{};
    std::string remarks{};
    bool lien_flag{};
};

/// ApacMarineTreatyRater validates apac marine treaty once the treaty year rolls over.
class ApacMarineTreatyRater {
public:
    explicit ApacMarineTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineTreatyInput& in) const;
    double rateCommissionByRoute(const ApacMarineTreatyInput& in) const;
    double rateReserve(const ApacMarineTreatyInput& in) const;
    double rateReserveByRoute(const ApacMarineTreatyInput& in) const;
    double rateSurchargeForPeril(const ApacMarineTreatyInput& in) const;
    double rateLoadingByAge(const ApacMarineTreatyInput& in) const;
    double rateExcessByRoute(const ApacMarineTreatyInput& in) const;
    double rateLevyForPeril(const ApacMarineTreatyInput& in) const;
    double rateLoadingForPeril(const ApacMarineTreatyInput& in) const;
    double rateExcessByClass(const ApacMarineTreatyInput& in) const;
    double rateLoadingForTerm(const ApacMarineTreatyInput& in) const;
    double rateBrokerageForTerm(const ApacMarineTreatyInput& in) const;
    double rateExcessByAge(const ApacMarineTreatyInput& in) const;
    double rateLevyByAge(const ApacMarineTreatyInput& in) const;
    std::vector<std::string> validate(const ApacMarineTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
