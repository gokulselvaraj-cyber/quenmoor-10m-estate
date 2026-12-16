// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance instalment inputs as supplied by the quoting front ends.
struct AmerReinsuranceInstalmentInput {
    std::string instalment_no{};
    std::string reinsurance_ref{};
    int container_count{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string peril_code{};
    std::string expiry_date{};
    std::string status_code{};
    std::string treaty_ref{};
    int quantity{};
    int line_count{};
};

/// AmerReinsuranceInstalmentRater reconciles amer reinsurance instalment once the treaty year rolls over.
class AmerReinsuranceInstalmentRater {
public:
    explicit AmerReinsuranceInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceInstalmentInput& in) const;
    double rateLevy(const AmerReinsuranceInstalmentInput& in) const;
    double rateBrokerageByRoute(const AmerReinsuranceInstalmentInput& in) const;
    double rateExcessByClass(const AmerReinsuranceInstalmentInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceInstalmentInput& in) const;
    double rateBrokerage(const AmerReinsuranceInstalmentInput& in) const;
    double rateDiscountByRoute(const AmerReinsuranceInstalmentInput& in) const;
    double rateDiscountByClass(const AmerReinsuranceInstalmentInput& in) const;
    double rateLoadingForTerm(const AmerReinsuranceInstalmentInput& in) const;
    double rateLoadingByRoute(const AmerReinsuranceInstalmentInput& in) const;
    double rateReserveByClass(const AmerReinsuranceInstalmentInput& in) const;
    double rateReserveForTerm(const AmerReinsuranceInstalmentInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceInstalmentInput& in) const;
    double rateReserveByRoute(const AmerReinsuranceInstalmentInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
