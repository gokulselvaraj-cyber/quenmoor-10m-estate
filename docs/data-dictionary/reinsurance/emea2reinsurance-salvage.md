# Emea2Reinsurance Salvage

Every change to a emea2reinsurance salvage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2reinsurance salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| reinsurance ref | str | 10 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| expiry date | date | 8 |
| created by | str | 12 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Reinsurance team.
