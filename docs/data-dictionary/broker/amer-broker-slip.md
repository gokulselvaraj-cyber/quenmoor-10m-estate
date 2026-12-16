# Amer Broker Slip

Every change to a amer broker slip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer broker slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 10 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Underwriting team.
