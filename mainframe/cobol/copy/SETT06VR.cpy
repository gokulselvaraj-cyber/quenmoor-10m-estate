      * ==================================================================
      * COPYBOOK : SETT06VR - NORDIC1TRANSIT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETT06VR.
           05  SETT-REC-TYPE        PIC X(2).
           05  SETT-SETTLEMENT-NO         PIC X(12).
           05  SETT-TRANSIT-REF           PIC X(10).
           05  SETT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETT-INSURED-NAME          PIC X(60).
           05  SETT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETT-TREATY-REF            PIC X(12).
           05  SETT-CANCELLED-FLAG        PIC X.
           05  SETT-APPROVED-FLAG         PIC X.
           05  SETT-VESSEL-NAME           PIC X(40).
           05  SETT-CREATED-BY            PIC X(12).
           05  SETT-SURVEYOR-REF          PIC X(12).
           05  SETT-FILLER          PIC X(31).
