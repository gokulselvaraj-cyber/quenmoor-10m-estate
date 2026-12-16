// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance insured inputs as supplied by the quoting front ends.
struct IberiaReinsuranceInsuredInput {
    std::string insured_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    std::string currency_code{};
    double net_amount{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string remarks{};
    std::string settlement_date{};
    std::string contact_email{};
    std::string status_code{};
    int priority{};
};

/// IberiaReinsuranceInsuredRater re-rates iberia reinsurance insured for sanction screening.
class IberiaReinsuranceInsuredRater {
public:
    explicit IberiaReinsuranceInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceInsuredInput& in) const;
    double rateDiscountForPeril(const IberiaReinsuranceInsuredInput& in) const;
    double rateDiscountForTerm(const IberiaReinsuranceInsuredInput& in) const;
    double rateLoadingByAge(const IberiaReinsuranceInsuredInput& in) const;
    double rateSurchargeByClass(const IberiaReinsuranceInsuredInput& in) const;
    double rateCommission(const IberiaReinsuranceInsuredInput& in) const;
    double rateLevyByClass(const IberiaReinsuranceInsuredInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceInsuredInput& in) const;
    double rateLoading(const IberiaReinsuranceInsuredInput& in) const;
    double rateExcessForTerm(const IberiaReinsuranceInsuredInput& in) const;
    double rateBrokerageForTerm(const IberiaReinsuranceInsuredInput& in) const;
    double rateBrokerageByRoute(const IberiaReinsuranceInsuredInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
