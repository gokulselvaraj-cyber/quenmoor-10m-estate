      * ==================================================================
      * COPYBOOK : EXCT06C3 - AMER1TRANSIT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT06C3.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCESS-NO             PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(10).
           05  EXCT-COUNTRY-CODE          PIC X(2).
           05  EXCT-VOYAGE-REF            PIC X(16).
           05  EXCT-CREATED-BY            PIC X(12).
           05  EXCT-VESSEL-NAME           PIC X(40).
           05  EXCT-INSURED-NAME          PIC X(60).
           05  EXCT-PERIL-CODE            PIC X(4).
           05  EXCT-SURVEYOR-REF          PIC X(12).
           05  EXCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCT-LIEN-FLAG             PIC X.
           05  EXCT-FILLER          PIC X(19).
