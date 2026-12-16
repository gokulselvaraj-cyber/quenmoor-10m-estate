// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project excess inputs as supplied by the quoting front ends.
struct ProjectExcessInput {
    std::string excess_no{};
    std::string project_ref{};
    double rate_pct{};
    bool approved_flag{};
    int container_count{};
    double reserve_amount{};
    double sum_insured{};
    std::string contact_email{};
    std::string status_code{};
    std::string created_ts{};
    std::string effective_date{};
    std::string insured_name{};
    std::string settlement_date{};
    bool lien_flag{};
};

/// ProjectExcessRater reports on project excess once the treaty year rolls over.
class ProjectExcessRater {
public:
    explicit ProjectExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectExcessInput& in) const;
    double rateReserveByClass(const ProjectExcessInput& in) const;
    double rateExcessForPeril(const ProjectExcessInput& in) const;
    double rateSurchargeForPeril(const ProjectExcessInput& in) const;
    double rateLevyByClass(const ProjectExcessInput& in) const;
    double rateBrokerageForTerm(const ProjectExcessInput& in) const;
    double rateSurchargeByAge(const ProjectExcessInput& in) const;
    double rateReserveByRoute(const ProjectExcessInput& in) const;
    double rateDiscountForTerm(const ProjectExcessInput& in) const;
    double rateBrokerageByClass(const ProjectExcessInput& in) const;
    double rateDiscount(const ProjectExcessInput& in) const;
    double rateReserveForPeril(const ProjectExcessInput& in) const;
    double rateSurchargeForTerm(const ProjectExcessInput& in) const;
    double rateReserve(const ProjectExcessInput& in) const;
    double rateLoadingForTerm(const ProjectExcessInput& in) const;
    std::vector<std::string> validate(const ProjectExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
