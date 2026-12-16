// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker statement inputs as supplied by the quoting front ends.
struct ApacBrokerStatementInput {
    std::string statement_no{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string country_code{};
    double sum_insured{};
    bool approved_flag{};
    bool lien_flag{};
    double tax_amount{};
    std::string contact_email{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string port_of_discharge{};
};

/// ApacBrokerStatementRater re-rates apac broker statement so finance can reconcile.
class ApacBrokerStatementRater {
public:
    explicit ApacBrokerStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerStatementInput& in) const;
    double rateReserveForPeril(const ApacBrokerStatementInput& in) const;
    double rateReserveByAge(const ApacBrokerStatementInput& in) const;
    double rateLoadingByAge(const ApacBrokerStatementInput& in) const;
    double rateSurchargeByRoute(const ApacBrokerStatementInput& in) const;
    double rateCommissionByRoute(const ApacBrokerStatementInput& in) const;
    double rateLevyByRoute(const ApacBrokerStatementInput& in) const;
    std::vector<std::string> validate(const ApacBrokerStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
