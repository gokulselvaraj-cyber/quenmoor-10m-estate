<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-commission-edit: fleet commission for the monthly bordereau --%>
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
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetCommission.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(fleetCommission.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${fleetCommission.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-commission.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetCommission.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCommission.voyageRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCommission.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCommission.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-commission.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetCommission.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${fleetCommission.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-commission.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCommission.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-commission.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCommission.brokerRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCommission.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCommission.commissionNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-commission.commission-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCommission.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-commission.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCommission.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-commission.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCommission.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-commission.cargo-class.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
