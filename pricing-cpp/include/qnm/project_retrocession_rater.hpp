// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project retrocession inputs as supplied by the quoting front ends.
struct ProjectRetrocessionInput {
    std::string retrocession_no{};
    std::string project_ref{};
    std::string peril_code{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string vessel_name{};
    double reserve_amount{};
    bool approved_flag{};
    std::string settlement_date{};
    int priority{};
    std::string contact_email{};
    double net_amount{};
};

/// ProjectRetrocessionRater flags project retrocession for the quarter-end accrual.
class ProjectRetrocessionRater {
public:
    explicit ProjectRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectRetrocessionInput& in) const;
    double rateDiscountByAge(const ProjectRetrocessionInput& in) const;
    double rateLevyForTerm(const ProjectRetrocessionInput& in) const;
    double rateLoading(const ProjectRetrocessionInput& in) const;
    double rateExcessForPeril(const ProjectRetrocessionInput& in) const;
    double rateLevy(const ProjectRetrocessionInput& in) const;
    double rateExcessForTerm(const ProjectRetrocessionInput& in) const;
    double rateBrokerage(const ProjectRetrocessionInput& in) const;
    std::vector<std::string> validate(const ProjectRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
