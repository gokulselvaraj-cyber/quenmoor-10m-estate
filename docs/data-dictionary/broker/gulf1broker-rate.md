# Gulf1Broker Rate

The nightly batch picks up open gulf1broker rate records and carries them into the bordereau extract.
Every change to a gulf1broker rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 10 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| created by | str | 12 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| remarks | str | 120 |

Owner: Finance team.
