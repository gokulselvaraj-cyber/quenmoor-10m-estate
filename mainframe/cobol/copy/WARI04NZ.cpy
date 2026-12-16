      * ==================================================================
      * COPYBOOK : WARI04NZ - LEVANT INLAND WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARI04NZ.
           05  WARI-REC-TYPE        PIC X(2).
           05  WARI-WARRANTY-NO           PIC X(12).
           05  WARI-INLAND-REF            PIC X(12).
           05  WARI-LIEN-FLAG             PIC X.
           05  WARI-SURVEYOR-REF          PIC X(12).
           05  WARI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARI-BROKER-REF            PIC X(14).
           05  WARI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARI-PORT-OF-LOADING       PIC X(5).
           05  WARI-FILLER          PIC X(39).
