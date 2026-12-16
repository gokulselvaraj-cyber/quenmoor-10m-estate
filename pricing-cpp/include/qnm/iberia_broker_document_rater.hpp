// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker document inputs as supplied by the quoting front ends.
struct IberiaBrokerDocumentInput {
    std::string document_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string effective_date{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string country_code{};
    std::string remarks{};
    std::string peril_code{};
};

/// IberiaBrokerDocumentRater flags iberia broker document ahead of the audit cut-off.
class IberiaBrokerDocumentRater {
public:
    explicit IberiaBrokerDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerDocumentInput& in) const;
    double rateLevyByAge(const IberiaBrokerDocumentInput& in) const;
    double rateSurchargeForTerm(const IberiaBrokerDocumentInput& in) const;
    double rateLevyForTerm(const IberiaBrokerDocumentInput& in) const;
    double rateBrokerageByClass(const IberiaBrokerDocumentInput& in) const;
    double rateExcessByRoute(const IberiaBrokerDocumentInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
