# Baltic1Broker Renewal

Underwriting authority limits apply to the baltic1broker renewal; amounts above the limit go to a referral queue.
Every change to a baltic1broker renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| created by | str | 12 |
| line count | int | 5 |
| country code | code | 2 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| remarks | str | 120 |

Owner: Reinsurance team.
