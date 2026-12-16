# Apac1Broker Certificate

The nightly batch picks up open apac1broker certificate records and carries them into the bordereau extract.
Every change to a apac1broker certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 12 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| tax amount | dec | 13 |
| container count | int | 5 |
| net amount | dec | 15 |

Owner: Reinsurance team.
