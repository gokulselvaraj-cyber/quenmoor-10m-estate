# Emea2Storage Rate

Underwriting authority limits apply to the emea2storage rate; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2storage rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 10 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| container count | int | 5 |

Owner: Claims team.
