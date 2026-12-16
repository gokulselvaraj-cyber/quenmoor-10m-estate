      * ==================================================================
      * COPYBOOK : ALLI07HY - IBERIA1INLAND ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLI07HY.
           05  ALLI-REC-TYPE        PIC X(2).
           05  ALLI-ALLOCATION-NO         PIC X(12).
           05  ALLI-INLAND-REF            PIC X(12).
           05  ALLI-STATUS-CODE           PIC X(3).
           05  ALLI-SURVEYOR-REF          PIC X(12).
           05  ALLI-REMARKS               PIC X(120).
           05  ALLI-BROKER-REF            PIC X(14).
           05  ALLI-VESSEL-NAME           PIC X(40).
           05  ALLI-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLI-LIEN-FLAG             PIC X.
           05  ALLI-FILLER          PIC X(38).
