      * ==================================================================
      * COPYBOOK : POLF06KO - AMER1FLEET POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLF06KO.
           05  POLF-REC-TYPE        PIC X(2).
           05  POLF-POLICY-NO             PIC X(12).
           05  POLF-FLEET-REF             PIC X(16).
           05  POLF-PRIORITY              PIC S9(9) COMP.
           05  POLF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLF-UPDATED-TS            PIC X(26).
           05  POLF-PERIL-CODE            PIC X(4).
           05  POLF-LINE-COUNT            PIC S9(9) COMP.
           05  POLF-QUANTITY              PIC S9(9) COMP.
           05  POLF-VOYAGE-REF            PIC X(16).
           05  POLF-CANCELLED-FLAG        PIC X.
           05  POLF-COUNTRY-CODE          PIC X(2).
           05  POLF-REMARKS               PIC X(120).
           05  POLF-INSURED-NAME          PIC X(60).
           05  POLF-CREATED-TS            PIC X(26).
           05  POLF-FILLER          PIC X(16).
