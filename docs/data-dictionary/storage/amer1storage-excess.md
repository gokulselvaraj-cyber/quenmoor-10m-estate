# Amer1Storage Excess

Every change to a amer1storage excess is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1storage excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| storage ref | str | 16 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| line count | int | 5 |
| vessel name | str | 40 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
