      * ==================================================================
      * COPYBOOK : CARO00PW - EMEA OFFSHORE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARO00PW.
           05  CARO-REC-TYPE        PIC X(2).
           05  CARO-CARRIER-NO            PIC X(12).
           05  CARO-OFFSHORE-REF          PIC X(16).
           05  CARO-VOYAGE-REF            PIC X(16).
           05  CARO-LINE-COUNT            PIC S9(9) COMP.
           05  CARO-CREATED-BY            PIC X(12).
           05  CARO-UPDATED-TS            PIC X(26).
           05  CARO-BROKER-REF            PIC X(14).
           05  CARO-REMARKS               PIC X(120).
           05  CARO-LIEN-FLAG             PIC X.
           05  CARO-FILLER          PIC X(36).
