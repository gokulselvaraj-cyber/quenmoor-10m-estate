      * ==================================================================
      * COPYBOOK : INSH04X3 - LEVANT HULL INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH04X3.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSURED-NO            PIC X(12).
           05  INSH-HULL-REF              PIC X(16).
           05  INSH-VESSEL-NAME           PIC X(40).
           05  INSH-TREATY-REF            PIC X(12).
           05  INSH-UPDATED-TS            PIC X(26).
           05  INSH-VOYAGE-REF            PIC X(16).
           05  INSH-CREATED-TS            PIC X(26).
           05  INSH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSH-QUANTITY              PIC S9(9) COMP.
           05  INSH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSH-SURVEYOR-REF          PIC X(12).
           05  INSH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSH-CREATED-BY            PIC X(12).
           05  INSH-FILLER          PIC X(31).
