// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine document inputs as supplied by the quoting front ends.
struct IberiaMarineDocumentInput {
    std::string document_no{};
    std::string marine_ref{};
    std::string peril_code{};
    std::string insured_name{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string settlement_date{};
    double gross_weight_kg{};
    std::string currency_code{};
    bool cancelled_flag{};
};

/// IberiaMarineDocumentRater flags iberia marine document when the surveyor report arrives.
class IberiaMarineDocumentRater {
public:
    explicit IberiaMarineDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineDocumentInput& in) const;
    double rateLoading(const IberiaMarineDocumentInput& in) const;
    double rateCommission(const IberiaMarineDocumentInput& in) const;
    double rateReserveByAge(const IberiaMarineDocumentInput& in) const;
    double rateReserveForPeril(const IberiaMarineDocumentInput& in) const;
    double rateBrokerage(const IberiaMarineDocumentInput& in) const;
    double rateLevyByRoute(const IberiaMarineDocumentInput& in) const;
    double rateLevy(const IberiaMarineDocumentInput& in) const;
    std::vector<std::string> validate(const IberiaMarineDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
