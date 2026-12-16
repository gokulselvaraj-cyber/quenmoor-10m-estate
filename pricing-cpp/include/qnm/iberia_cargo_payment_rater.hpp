// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo payment inputs as supplied by the quoting front ends.
struct IberiaCargoPaymentInput {
    std::string payment_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    std::string vessel_name{};
    std::string settlement_date{};
    int priority{};
    double gross_amount{};
    double deductible_amount{};
    bool lien_flag{};
    std::string updated_ts{};
};

/// IberiaCargoPaymentRater validates iberia cargo payment for the nightly close.
class IberiaCargoPaymentRater {
public:
    explicit IberiaCargoPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoPaymentInput& in) const;
    double rateLoadingByClass(const IberiaCargoPaymentInput& in) const;
    double rateBrokerageForTerm(const IberiaCargoPaymentInput& in) const;
    double rateCommissionByClass(const IberiaCargoPaymentInput& in) const;
    double rateCommissionByRoute(const IberiaCargoPaymentInput& in) const;
    std::vector<std::string> validate(const IberiaCargoPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
