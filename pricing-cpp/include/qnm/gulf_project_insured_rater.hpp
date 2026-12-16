// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project insured inputs as supplied by the quoting front ends.
struct GulfProjectInsuredInput {
    std::string insured_no{};
    std::string project_ref{};
    bool approved_flag{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string currency_code{};
    bool cancelled_flag{};
    int line_count{};
    std::string remarks{};
    std::string created_ts{};
    std::string treaty_ref{};
    double deductible_amount{};
};

/// GulfProjectInsuredRater extracts gulf project insured once the treaty year rolls over.
class GulfProjectInsuredRater {
public:
    explicit GulfProjectInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectInsuredInput& in) const;
    double rateBrokerageByRoute(const GulfProjectInsuredInput& in) const;
    double rateDiscountForTerm(const GulfProjectInsuredInput& in) const;
    double rateSurchargeForTerm(const GulfProjectInsuredInput& in) const;
    double rateReserve(const GulfProjectInsuredInput& in) const;
    double rateLoadingByRoute(const GulfProjectInsuredInput& in) const;
    double rateBrokerageByClass(const GulfProjectInsuredInput& in) const;
    double rateCommission(const GulfProjectInsuredInput& in) const;
    double rateDiscountByClass(const GulfProjectInsuredInput& in) const;
    double rateLoadingForPeril(const GulfProjectInsuredInput& in) const;
    double rateDiscountForPeril(const GulfProjectInsuredInput& in) const;
    double rateSurchargeByAge(const GulfProjectInsuredInput& in) const;
    double rateReserveByClass(const GulfProjectInsuredInput& in) const;
    double rateDiscount(const GulfProjectInsuredInput& in) const;
    std::vector<std::string> validate(const GulfProjectInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
