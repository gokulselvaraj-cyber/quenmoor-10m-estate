<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-ledger-list: broker ledger for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Ledger" />
</jsp:include>
<div class="qnm-page qnm-broker-ledger">
  <h1>Broker Ledger</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Ledger no</th>
      <th>Broker ref</th>
      <th>Net amount</th>
      <th>Quantity</th>
      <th>Expiry date</th>
      <th>Vessel name</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerLedgerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.ledgerNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(brokerLedger.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${brokerLedger.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-ledger.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLedger.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-ledger.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLedger.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-ledger.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLedger.lienFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ledgerNo">Ledger no</label>
    <input type="text" id="ledgerNo" name="ledgerNo" value="${fn:escapeXml(brokerLedger.ledgerNo)}" />
    <span class="hint"><fmt:message key="hint.ledger-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(brokerLedger.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${brokerLedger.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-ledger.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLedger.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-ledger.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLedger.ledgerNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.ledgerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLedger.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-ledger.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerLedger.ledgerNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLedger.quantity == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLedger.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-ledger.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLedger.settlementDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerLedger.netAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLedger.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-ledger.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLedger.approvedFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerLedger.settlementDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(brokerLedger.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${brokerLedger.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-ledger.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLedger.treatyRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerLedger.treatyRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerLedger.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerLedger.ledgerNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.ledgerNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerLedger.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerLedger.settlementDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerLedger.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-ledger.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerLedger.quantity == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(brokerLedger.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerLedger.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerLedger.grossWeightKg == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerLedger.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
