# Iberia1Broker Lineslip

Every change to a iberia1broker lineslip is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1broker lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 12 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |

Owner: Claims team.
