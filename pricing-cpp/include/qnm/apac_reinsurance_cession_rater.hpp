// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance cession inputs as supplied by the quoting front ends.
struct ApacReinsuranceCessionInput {
    std::string cession_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    double gross_weight_kg{};
    bool approved_flag{};
    int priority{};
    int quantity{};
    std::string voyage_ref{};
    double rate_pct{};
};

/// ApacReinsuranceCessionRater posts apac reinsurance cession once the treaty year rolls over.
class ApacReinsuranceCessionRater {
public:
    explicit ApacReinsuranceCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceCessionInput& in) const;
    double rateReserveForPeril(const ApacReinsuranceCessionInput& in) const;
    double rateBrokerageByRoute(const ApacReinsuranceCessionInput& in) const;
    double rateLoadingForTerm(const ApacReinsuranceCessionInput& in) const;
    double rateLevyByAge(const ApacReinsuranceCessionInput& in) const;
    double rateCommissionByAge(const ApacReinsuranceCessionInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceCessionInput& in) const;
    double rateLevyForTerm(const ApacReinsuranceCessionInput& in) const;
    double rateDiscountForTerm(const ApacReinsuranceCessionInput& in) const;
    double rateLevyByClass(const ApacReinsuranceCessionInput& in) const;
    double rateSurchargeByRoute(const ApacReinsuranceCessionInput& in) const;
    double rateReserveByAge(const ApacReinsuranceCessionInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
