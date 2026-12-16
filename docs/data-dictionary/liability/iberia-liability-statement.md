# Iberia Liability Statement

The nightly batch picks up open iberia liability statement records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia liability statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| liability ref | str | 10 |
| contact email | str | 80 |
| container count | int | 5 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| remarks | str | 120 |

Owner: Claims team.
