      * ==================================================================
      * COPYBOOK : STAH0809 - GULF1HULL STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAH0809.
           05  STAH-REC-TYPE        PIC X(2).
           05  STAH-STATEMENT-NO          PIC X(12).
           05  STAH-HULL-REF              PIC X(16).
           05  STAH-LINE-COUNT            PIC S9(9) COMP.
           05  STAH-UPDATED-TS            PIC X(26).
           05  STAH-PRIORITY              PIC S9(9) COMP.
           05  STAH-REMARKS               PIC X(120).
           05  STAH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAH-BROKER-REF            PIC X(14).
           05  STAH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAH-VESSEL-NAME           PIC X(40).
           05  STAH-LIEN-FLAG             PIC X.
           05  STAH-FILLER          PIC X(25).
