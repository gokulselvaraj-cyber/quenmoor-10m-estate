<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-commission-detail: fleet commission for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Commission" />
</jsp:include>
<div class="qnm-page qnm-fleet-commission">
  <h1>Fleet Commission</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Commission no</th>
      <th>Fleet ref</th>
      <th>Insured name</th>
      <th>Gross amount</th>
      <th>Created by</th>
      <th>Broker ref</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetCommissionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.commissionNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${fleetCommission.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCommission.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCommission.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-commission.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCommission.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-commission.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(fleetCommission.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${fleetCommission.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-commission.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetCommission.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${fleetCommission.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-commission.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCommission.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-commission.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCommission.commissionNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCommission.commissionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetCommission.surveyorRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCommission.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCommission.commissionNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-commission.commission-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCommission.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-commission.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCommission.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-commission.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(fleetCommission.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${fleetCommission.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-commission.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetCommission.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
