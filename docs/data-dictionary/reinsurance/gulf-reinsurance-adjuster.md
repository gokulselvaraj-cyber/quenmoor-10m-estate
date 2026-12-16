# Gulf Reinsurance Adjuster

Every change to a gulf reinsurance adjuster is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf reinsurance adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| reinsurance ref | str | 16 |
| remarks | str | 120 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| created by | str | 12 |

Owner: Underwriting team.
