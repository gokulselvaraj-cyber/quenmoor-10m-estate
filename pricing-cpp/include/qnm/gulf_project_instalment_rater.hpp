// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project instalment inputs as supplied by the quoting front ends.
struct GulfProjectInstalmentInput {
    std::string instalment_no{};
    std::string project_ref{};
    std::string created_ts{};
    std::string status_code{};
    double net_amount{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string contact_email{};
    std::string created_by{};
    std::string currency_code{};
};

/// GulfProjectInstalmentRater posts gulf project instalment for the quarter-end accrual.
class GulfProjectInstalmentRater {
public:
    explicit GulfProjectInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectInstalmentInput& in) const;
    double rateSurchargeByAge(const GulfProjectInstalmentInput& in) const;
    double rateCommission(const GulfProjectInstalmentInput& in) const;
    double rateReserveByRoute(const GulfProjectInstalmentInput& in) const;
    double rateExcessByRoute(const GulfProjectInstalmentInput& in) const;
    double rateExcessForTerm(const GulfProjectInstalmentInput& in) const;
    double rateLevy(const GulfProjectInstalmentInput& in) const;
    double rateLevyForPeril(const GulfProjectInstalmentInput& in) const;
    double rateBrokerageForPeril(const GulfProjectInstalmentInput& in) const;
    double rateSurchargeByRoute(const GulfProjectInstalmentInput& in) const;
    double rateReserveByClass(const GulfProjectInstalmentInput& in) const;
    double rateLoadingForPeril(const GulfProjectInstalmentInput& in) const;
    std::vector<std::string> validate(const GulfProjectInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
