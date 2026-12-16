// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore insured inputs as supplied by the quoting front ends.
struct ApacOffshoreInsuredInput {
    std::string insured_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    bool lien_flag{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string contact_email{};
};

/// ApacOffshoreInsuredRater screens apac offshore insured for sanction screening.
class ApacOffshoreInsuredRater {
public:
    explicit ApacOffshoreInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreInsuredInput& in) const;
    double rateBrokerageByAge(const ApacOffshoreInsuredInput& in) const;
    double rateCommissionForPeril(const ApacOffshoreInsuredInput& in) const;
    double rateDiscountByAge(const ApacOffshoreInsuredInput& in) const;
    double rateSurchargeByClass(const ApacOffshoreInsuredInput& in) const;
    double rateBrokerageForPeril(const ApacOffshoreInsuredInput& in) const;
    double rateLevyByRoute(const ApacOffshoreInsuredInput& in) const;
    double rateSurcharge(const ApacOffshoreInsuredInput& in) const;
    double rateBrokerageForTerm(const ApacOffshoreInsuredInput& in) const;
    double rateLoadingByAge(const ApacOffshoreInsuredInput& in) const;
    double rateReserveByAge(const ApacOffshoreInsuredInput& in) const;
    double rateLoading(const ApacOffshoreInsuredInput& in) const;
    double rateDiscountByRoute(const ApacOffshoreInsuredInput& in) const;
    double rateLoadingByRoute(const ApacOffshoreInsuredInput& in) const;
    double rateCommissionByAge(const ApacOffshoreInsuredInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
