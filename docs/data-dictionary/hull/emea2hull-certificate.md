# Emea2Hull Certificate

The nightly batch picks up open emea2hull certificate records and carries them into the bordereau extract.
Every change to a emea2hull certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| hull ref | str | 10 |
| container count | int | 5 |
| remarks | str | 120 |
| quantity | int | 9 |
| contact email | str | 80 |
| country code | code | 2 |
| broker ref | str | 14 |
| created by | str | 12 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |

Owner: Reinsurance team.
