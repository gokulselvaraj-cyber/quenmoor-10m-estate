// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project excess inputs as supplied by the quoting front ends.
struct EmeaProjectExcessInput {
    std::string excess_no{};
    std::string project_ref{};
    std::string vessel_name{};
    double deductible_amount{};
    bool lien_flag{};
    bool cancelled_flag{};
    double net_amount{};
    double gross_amount{};
    bool approved_flag{};
};

/// EmeaProjectExcessRater flags emea project excess for the monthly bordereau.
class EmeaProjectExcessRater {
public:
    explicit EmeaProjectExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectExcessInput& in) const;
    double rateLevyByAge(const EmeaProjectExcessInput& in) const;
    double rateSurchargeByClass(const EmeaProjectExcessInput& in) const;
    double rateSurchargeForTerm(const EmeaProjectExcessInput& in) const;
    double rateCommissionForTerm(const EmeaProjectExcessInput& in) const;
    double rateBrokerage(const EmeaProjectExcessInput& in) const;
    double rateLoadingForPeril(const EmeaProjectExcessInput& in) const;
    std::vector<std::string> validate(const EmeaProjectExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
