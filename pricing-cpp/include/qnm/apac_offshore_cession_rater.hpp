// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore cession inputs as supplied by the quoting front ends.
struct ApacOffshoreCessionInput {
    std::string cession_no{};
    std::string offshore_ref{};
    std::string created_ts{};
    std::string created_by{};
    int quantity{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string remarks{};
    std::string insured_name{};
    std::string effective_date{};
};

/// ApacOffshoreCessionRater archives apac offshore cession for the monthly bordereau.
class ApacOffshoreCessionRater {
public:
    explicit ApacOffshoreCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreCessionInput& in) const;
    double rateSurcharge(const ApacOffshoreCessionInput& in) const;
    double rateExcessForTerm(const ApacOffshoreCessionInput& in) const;
    double rateLevyByClass(const ApacOffshoreCessionInput& in) const;
    double rateSurchargeByAge(const ApacOffshoreCessionInput& in) const;
    double rateLoadingByClass(const ApacOffshoreCessionInput& in) const;
    double rateBrokerageByAge(const ApacOffshoreCessionInput& in) const;
    double rateBrokerageByClass(const ApacOffshoreCessionInput& in) const;
    double rateLoadingByAge(const ApacOffshoreCessionInput& in) const;
    double rateBrokerage(const ApacOffshoreCessionInput& in) const;
    double rateCommissionByRoute(const ApacOffshoreCessionInput& in) const;
    double rateSurchargeByRoute(const ApacOffshoreCessionInput& in) const;
    double rateReserveForPeril(const ApacOffshoreCessionInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
