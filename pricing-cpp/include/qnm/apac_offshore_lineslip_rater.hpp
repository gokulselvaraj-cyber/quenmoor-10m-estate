// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore lineslip inputs as supplied by the quoting front ends.
struct ApacOffshoreLineslipInput {
    std::string lineslip_no{};
    std::string offshore_ref{};
    bool lien_flag{};
    int container_count{};
    std::string updated_ts{};
    int priority{};
    double net_amount{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string contact_email{};
    double sum_insured{};
    double rate_pct{};
    std::string cargo_class{};
};

/// ApacOffshoreLineslipRater reconciles apac offshore lineslip for sanction screening.
class ApacOffshoreLineslipRater {
public:
    explicit ApacOffshoreLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreLineslipInput& in) const;
    double rateLevyByClass(const ApacOffshoreLineslipInput& in) const;
    double rateLoadingByClass(const ApacOffshoreLineslipInput& in) const;
    double rateCommissionForTerm(const ApacOffshoreLineslipInput& in) const;
    double rateReserveForTerm(const ApacOffshoreLineslipInput& in) const;
    double rateReserveByAge(const ApacOffshoreLineslipInput& in) const;
    double rateSurcharge(const ApacOffshoreLineslipInput& in) const;
    double rateLevy(const ApacOffshoreLineslipInput& in) const;
    double rateExcessByClass(const ApacOffshoreLineslipInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
