# Baltic1Transit Peril

Every change to a baltic1transit peril is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1transit peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 12 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| remarks | str | 120 |
| line count | int | 5 |

Owner: Underwriting team.
