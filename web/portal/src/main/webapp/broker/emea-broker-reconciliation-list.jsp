<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-broker-reconciliation-list: emea broker reconciliation when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Broker Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-emea-broker-reconciliation">
  <h1>Emea Broker Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Broker ref</th>
      <th>Rate pct</th>
      <th>Vessel name</th>
      <th>Cancelled flag</th>
      <th>Gross weight kg</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaBrokerReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaBrokerReconciliation.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-reconciliation.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerReconciliation.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-reconciliation.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerReconciliation.vesselName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerReconciliation.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaBrokerReconciliation.cancelledFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerReconciliation.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerReconciliation.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-reconciliation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerReconciliation.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-reconciliation.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaBrokerReconciliation.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerReconciliation.grossWeightKg == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerReconciliation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerReconciliation.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-reconciliation.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerReconciliation.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-reconciliation.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerReconciliation.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-reconciliation.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerReconciliation.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-reconciliation.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaBrokerReconciliation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${emeaBrokerReconciliation.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-reconciliation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerReconciliation.createdTs == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerReconciliation.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaBrokerReconciliation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaBrokerReconciliation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaBrokerReconciliation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${emeaBrokerReconciliation.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-reconciliation.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerReconciliation.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-reconciliation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerReconciliation.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-reconciliation.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerReconciliation.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-reconciliation.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaBrokerReconciliation.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${emeaBrokerReconciliation.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-reconciliation.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reconciliationNo">Reconciliation no</label>
    <input type="text" id="reconciliationNo" name="reconciliationNo" value="${fn:escapeXml(emeaBrokerReconciliation.reconciliationNo)}" />
    <span class="hint"><fmt:message key="hint.reconciliation-no" /></span>
  </div>
  <c:if test="${emeaBrokerReconciliation.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-reconciliation.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaBrokerReconciliation.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
