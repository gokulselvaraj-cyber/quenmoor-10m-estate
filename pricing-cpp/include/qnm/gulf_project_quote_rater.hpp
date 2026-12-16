// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project quote inputs as supplied by the quoting front ends.
struct GulfProjectQuoteInput {
    std::string quote_no{};
    std::string project_ref{};
    int line_count{};
    std::string settlement_date{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string surveyor_ref{};
};

/// GulfProjectQuoteRater loads gulf project quote when the surveyor report arrives.
class GulfProjectQuoteRater {
public:
    explicit GulfProjectQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectQuoteInput& in) const;
    double rateReserveByRoute(const GulfProjectQuoteInput& in) const;
    double rateLoadingForTerm(const GulfProjectQuoteInput& in) const;
    double rateSurchargeForPeril(const GulfProjectQuoteInput& in) const;
    double rateSurchargeByClass(const GulfProjectQuoteInput& in) const;
    double rateCommissionByClass(const GulfProjectQuoteInput& in) const;
    double rateExcessByClass(const GulfProjectQuoteInput& in) const;
    double rateReserve(const GulfProjectQuoteInput& in) const;
    double rateReserveByClass(const GulfProjectQuoteInput& in) const;
    std::vector<std::string> validate(const GulfProjectQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
