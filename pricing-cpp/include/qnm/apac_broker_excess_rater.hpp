// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker excess inputs as supplied by the quoting front ends.
struct ApacBrokerExcessInput {
    std::string excess_no{};
    std::string broker_ref{};
    std::string created_by{};
    std::string vessel_name{};
    int container_count{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string remarks{};
    double reserve_amount{};
    std::string peril_code{};
    double deductible_amount{};
    std::string updated_ts{};
    std::string expiry_date{};
    bool approved_flag{};
};

/// ApacBrokerExcessRater validates apac broker excess before it reaches the ledger.
class ApacBrokerExcessRater {
public:
    explicit ApacBrokerExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerExcessInput& in) const;
    double rateCommissionForPeril(const ApacBrokerExcessInput& in) const;
    double rateSurchargeForTerm(const ApacBrokerExcessInput& in) const;
    double rateLoading(const ApacBrokerExcessInput& in) const;
    double rateDiscountByAge(const ApacBrokerExcessInput& in) const;
    double rateLoadingByRoute(const ApacBrokerExcessInput& in) const;
    double rateReserve(const ApacBrokerExcessInput& in) const;
    double rateLevyForPeril(const ApacBrokerExcessInput& in) const;
    double rateSurchargeByRoute(const ApacBrokerExcessInput& in) const;
    double rateDiscountForTerm(const ApacBrokerExcessInput& in) const;
    std::vector<std::string> validate(const ApacBrokerExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
