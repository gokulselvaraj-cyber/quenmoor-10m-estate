      * ==================================================================
      * COPYBOOK : TREH06WK - NORDIC1HULL TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREH06WK.
           05  TREH-REC-TYPE        PIC X(2).
           05  TREH-TREATY-NO             PIC X(12).
           05  TREH-HULL-REF              PIC X(16).
           05  TREH-CANCELLED-FLAG        PIC X.
           05  TREH-TREATY-REF            PIC X(12).
           05  TREH-REMARKS               PIC X(120).
           05  TREH-CREATED-BY            PIC X(12).
           05  TREH-PRIORITY              PIC S9(9) COMP.
           05  TREH-VESSEL-NAME           PIC X(40).
           05  TREH-BROKER-REF            PIC X(14).
           05  TREH-FILLER          PIC X(36).
