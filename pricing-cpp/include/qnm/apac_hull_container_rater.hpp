// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull container inputs as supplied by the quoting front ends.
struct ApacHullContainerInput {
    std::string container_no{};
    std::string hull_ref{};
    std::string contact_email{};
    int priority{};
    int quantity{};
    std::string created_by{};
    bool lien_flag{};
    double deductible_amount{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string peril_code{};
};

/// ApacHullContainerRater validates apac hull container after the broker amends the slip.
class ApacHullContainerRater {
public:
    explicit ApacHullContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullContainerInput& in) const;
    double rateCommissionForTerm(const ApacHullContainerInput& in) const;
    double rateLoadingByRoute(const ApacHullContainerInput& in) const;
    double rateDiscountByAge(const ApacHullContainerInput& in) const;
    double rateCommissionForPeril(const ApacHullContainerInput& in) const;
    double rateBrokerageForPeril(const ApacHullContainerInput& in) const;
    double rateReserveByAge(const ApacHullContainerInput& in) const;
    double rateCommission(const ApacHullContainerInput& in) const;
    double rateExcessForTerm(const ApacHullContainerInput& in) const;
    double rateExcessByClass(const ApacHullContainerInput& in) const;
    double rateReserve(const ApacHullContainerInput& in) const;
    double rateLevyByRoute(const ApacHullContainerInput& in) const;
    double rateBrokerageByAge(const ApacHullContainerInput& in) const;
    double rateDiscountForPeril(const ApacHullContainerInput& in) const;
    double rateSurchargeByRoute(const ApacHullContainerInput& in) const;
    std::vector<std::string> validate(const ApacHullContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
