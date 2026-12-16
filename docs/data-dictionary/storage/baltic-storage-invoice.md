# Baltic Storage Invoice

Every change to a baltic storage invoice is written to the audit table with the user id and a timestamp.
Every change to a baltic storage invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| storage ref | str | 12 |
| sum insured | dec | 15 |
| container count | int | 5 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Operations team.
