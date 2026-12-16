      * ==================================================================
      * COPYBOOK : RENO06Z5 - NORDIC1OFFSHORE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENO06Z5.
           05  RENO-REC-TYPE        PIC X(2).
           05  RENO-RENEWAL-NO            PIC X(12).
           05  RENO-OFFSHORE-REF          PIC X(10).
           05  RENO-VESSEL-NAME           PIC X(40).
           05  RENO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENO-VOYAGE-REF            PIC X(16).
           05  RENO-BROKER-REF            PIC X(14).
           05  RENO-INSURED-NAME          PIC X(60).
           05  RENO-STATUS-CODE           PIC X(3).
           05  RENO-LIEN-FLAG             PIC X.
           05  RENO-FILLER          PIC X(33).
