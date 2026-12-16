# Amer Liability Certificate

Every change to a amer liability certificate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer liability certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |

Owner: Operations team.
