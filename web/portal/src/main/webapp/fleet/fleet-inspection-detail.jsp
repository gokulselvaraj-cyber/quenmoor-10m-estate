<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-inspection-detail: fleet inspection ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Inspection" />
</jsp:include>
<div class="qnm-page qnm-fleet-inspection">
  <h1>Fleet Inspection</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Inspection no</th>
      <th>Fleet ref</th>
      <th>Container count</th>
      <th>Rate pct</th>
      <th>Voyage ref</th>
      <th>Net amount</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetInspectionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.inspectionNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(fleetInspection.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${fleetInspection.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-inspection.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInspection.ratePct == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInspection.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInspection.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-inspection.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInspection.voyageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInspection.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(fleetInspection.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(fleetInspection.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(fleetInspection.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${fleetInspection.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-inspection.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInspection.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-inspection.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(fleetInspection.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${fleetInspection.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-inspection.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInspection.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-inspection.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetInspection.grossAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetInspection.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetInspection.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-inspection.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInspection.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-inspection.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetInspection.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-inspection.net-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
