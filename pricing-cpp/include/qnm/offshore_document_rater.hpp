// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore document inputs as supplied by the quoting front ends.
struct OffshoreDocumentInput {
    std::string document_no{};
    std::string offshore_ref{};
    int line_count{};
    double reserve_amount{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string created_by{};
    std::string peril_code{};
    std::string created_ts{};
    double rate_pct{};
    std::string settlement_date{};
};

/// OffshoreDocumentRater approves offshore document once the treaty year rolls over.
class OffshoreDocumentRater {
public:
    explicit OffshoreDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreDocumentInput& in) const;
    double rateExcessForTerm(const OffshoreDocumentInput& in) const;
    double rateCommissionByClass(const OffshoreDocumentInput& in) const;
    double rateExcessByAge(const OffshoreDocumentInput& in) const;
    double rateReserve(const OffshoreDocumentInput& in) const;
    double rateSurchargeByRoute(const OffshoreDocumentInput& in) const;
    double rateDiscountForTerm(const OffshoreDocumentInput& in) const;
    double rateSurcharge(const OffshoreDocumentInput& in) const;
    double rateExcess(const OffshoreDocumentInput& in) const;
    double rateCommissionByRoute(const OffshoreDocumentInput& in) const;
    double rateBrokerageForTerm(const OffshoreDocumentInput& in) const;
    double rateBrokerageForPeril(const OffshoreDocumentInput& in) const;
    double rateBrokerageByRoute(const OffshoreDocumentInput& in) const;
    double rateDiscountByClass(const OffshoreDocumentInput& in) const;
    double rateDiscountForPeril(const OffshoreDocumentInput& in) const;
    std::vector<std::string> validate(const OffshoreDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
