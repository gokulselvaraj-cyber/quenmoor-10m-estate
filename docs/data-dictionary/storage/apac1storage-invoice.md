# Apac1Storage Invoice

Every change to a apac1storage invoice is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1storage invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 10 |
| vessel name | str | 40 |
| remarks | str | 120 |
| broker ref | str | 14 |
| status code | code | 3 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |
| contact email | str | 80 |

Owner: Finance team.
