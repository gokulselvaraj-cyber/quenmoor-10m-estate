// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project endorsement inputs as supplied by the quoting front ends.
struct IberiaProjectEndorsementInput {
    std::string endorsement_no{};
    std::string project_ref{};
    std::string updated_ts{};
    std::string currency_code{};
    std::string remarks{};
    std::string contact_email{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string settlement_date{};
    int quantity{};
    std::string status_code{};
    std::string created_by{};
};

/// IberiaProjectEndorsementRater validates iberia project endorsement when the vessel changes flag.
class IberiaProjectEndorsementRater {
public:
    explicit IberiaProjectEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectEndorsementInput& in) const;
    double rateExcess(const IberiaProjectEndorsementInput& in) const;
    double rateLevyForPeril(const IberiaProjectEndorsementInput& in) const;
    double rateSurchargeByAge(const IberiaProjectEndorsementInput& in) const;
    double rateCommissionByRoute(const IberiaProjectEndorsementInput& in) const;
    double rateCommissionByClass(const IberiaProjectEndorsementInput& in) const;
    double rateDiscount(const IberiaProjectEndorsementInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectEndorsementInput& in) const;
    std::vector<std::string> validate(const IberiaProjectEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
