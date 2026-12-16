# Levant2Storage Renewal

Underwriting authority limits apply to the levant2storage renewal; amounts above the limit go to a referral queue.
Every change to a levant2storage renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| storage ref | str | 12 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| quantity | int | 9 |
| line count | int | 5 |
| remarks | str | 120 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
