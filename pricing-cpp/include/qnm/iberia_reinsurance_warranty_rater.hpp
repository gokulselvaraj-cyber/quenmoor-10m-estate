// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance warranty inputs as supplied by the quoting front ends.
struct IberiaReinsuranceWarrantyInput {
    std::string warranty_no{};
    std::string reinsurance_ref{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string remarks{};
    double rate_pct{};
    std::string expiry_date{};
    std::string insured_name{};
    int priority{};
    double net_amount{};
    std::string contact_email{};
    bool approved_flag{};
    std::string treaty_ref{};
    int quantity{};
};

/// IberiaReinsuranceWarrantyRater validates iberia reinsurance warranty for the monthly bordereau.
class IberiaReinsuranceWarrantyRater {
public:
    explicit IberiaReinsuranceWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceWarrantyInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceWarrantyInput& in) const;
    double rateExcessForTerm(const IberiaReinsuranceWarrantyInput& in) const;
    double rateCommissionByRoute(const IberiaReinsuranceWarrantyInput& in) const;
    double rateBrokerageForPeril(const IberiaReinsuranceWarrantyInput& in) const;
    double rateLoading(const IberiaReinsuranceWarrantyInput& in) const;
    double rateExcessByClass(const IberiaReinsuranceWarrantyInput& in) const;
    double rateReserveForPeril(const IberiaReinsuranceWarrantyInput& in) const;
    double rateSurchargeByAge(const IberiaReinsuranceWarrantyInput& in) const;
    double rateBrokerage(const IberiaReinsuranceWarrantyInput& in) const;
    double rateSurchargeByRoute(const IberiaReinsuranceWarrantyInput& in) const;
    double rateLevyByAge(const IberiaReinsuranceWarrantyInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
