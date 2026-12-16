# Baltic1Broker Lineslip

Every change to a baltic1broker lineslip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1broker lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 12 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| peril code | code | 4 |

Owner: Reinsurance team.
