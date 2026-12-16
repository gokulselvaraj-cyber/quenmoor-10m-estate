<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-warranty-summary: fleet warranty for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Warranty" />
</jsp:include>
<div class="qnm-page qnm-fleet-warranty">
  <h1>Fleet Warranty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Warranty no</th>
      <th>Fleet ref</th>
      <th>Voyage ref</th>
      <th>Surveyor ref</th>
      <th>Port of loading</th>
      <th>Port of discharge</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetWarrantyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.warrantyNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetWarranty.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-warranty.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetWarranty.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-warranty.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(fleetWarranty.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetWarranty.warrantyNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetWarranty.warrantyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetWarranty.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetWarranty.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetWarranty.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-warranty.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetWarranty.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-warranty.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetWarranty.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-warranty.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${fleetWarranty.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-warranty.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetWarranty.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetWarranty.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetWarranty.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-warranty.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(fleetWarranty.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetWarranty.approvedFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetWarranty.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
