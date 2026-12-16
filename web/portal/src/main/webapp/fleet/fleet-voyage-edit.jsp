<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-voyage-edit: fleet voyage after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Voyage" />
</jsp:include>
<div class="qnm-page qnm-fleet-voyage">
  <h1>Fleet Voyage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Voyage no</th>
      <th>Fleet ref</th>
      <th>Peril code</th>
      <th>Gross amount</th>
      <th>Treaty ref</th>
      <th>Updated ts</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetVoyageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.voyageNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(fleetVoyage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetVoyage.updatedTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVoyage.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(fleetVoyage.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${fleetVoyage.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-voyage.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVoyage.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-voyage.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVoyage.treatyRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVoyage.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetVoyage.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-voyage.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(fleetVoyage.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${fleetVoyage.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-voyage.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVoyage.ratePct == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVoyage.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetVoyage.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-voyage.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVoyage.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-voyage.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVoyage.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-voyage.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVoyage.settlementDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVoyage.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetVoyage.approvedFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVoyage.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetVoyage.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-voyage.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVoyage.grossAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVoyage.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetVoyage.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetVoyage.fleetRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVoyage.fleetRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
