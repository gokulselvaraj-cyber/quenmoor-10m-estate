# Apac Transit Statement

Underwriting authority limits apply to the apac transit statement; amounts above the limit go to a referral queue.
The nightly batch picks up open apac transit statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| transit ref | str | 10 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| country code | code | 2 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| contact email | str | 80 |

Owner: Underwriting team.
