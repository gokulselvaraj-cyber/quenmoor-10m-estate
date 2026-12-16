<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-commission-detail: broker commission before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Commission" />
</jsp:include>
<div class="qnm-page qnm-broker-commission">
  <h1>Broker Commission</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Commission no</th>
      <th>Broker ref</th>
      <th>Reserve amount</th>
      <th>Country code</th>
      <th>Port of discharge</th>
      <th>Priority</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerCommissionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.commissionNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerCommission.createdBy == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCommission.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(brokerCommission.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(brokerCommission.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${brokerCommission.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-commission.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCommission.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-commission.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCommission.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-commission.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCommission.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-commission.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerCommission.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${brokerCommission.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-commission.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCommission.createdBy == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCommission.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerCommission.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-commission.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCommission.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-commission.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCommission.grossAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCommission.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerCommission.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-commission.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCommission.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-commission.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerCommission.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerCommission.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(brokerCommission.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${brokerCommission.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-commission.priority.notice" />
    </div>
  </c:if>
  <c:if test="${brokerCommission.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-commission.effective-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
