// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance treaty inputs as supplied by the quoting front ends.
struct ApacReinsuranceTreatyInput {
    std::string treaty_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    std::string peril_code{};
    std::string contact_email{};
    std::string updated_ts{};
    std::string remarks{};
    std::string effective_date{};
    std::string insured_name{};
    double exposure_amount{};
};

/// ApacReinsuranceTreatyRater loads apac reinsurance treaty when the vessel changes flag.
class ApacReinsuranceTreatyRater {
public:
    explicit ApacReinsuranceTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceTreatyInput& in) const;
    double rateBrokerageByClass(const ApacReinsuranceTreatyInput& in) const;
    double rateReserveByAge(const ApacReinsuranceTreatyInput& in) const;
    double rateLevyByRoute(const ApacReinsuranceTreatyInput& in) const;
    double rateSurcharge(const ApacReinsuranceTreatyInput& in) const;
    double rateExcessForPeril(const ApacReinsuranceTreatyInput& in) const;
    double rateExcessByAge(const ApacReinsuranceTreatyInput& in) const;
    double rateSurchargeByAge(const ApacReinsuranceTreatyInput& in) const;
    double rateReserve(const ApacReinsuranceTreatyInput& in) const;
    double rateDiscountForTerm(const ApacReinsuranceTreatyInput& in) const;
    double rateCommissionForPeril(const ApacReinsuranceTreatyInput& in) const;
    double rateSurchargeByRoute(const ApacReinsuranceTreatyInput& in) const;
    double rateExcess(const ApacReinsuranceTreatyInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceTreatyInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
