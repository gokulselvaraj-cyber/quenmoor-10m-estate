<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-voyage-summary: fleet voyage once the treaty year rolls over --%>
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
  <c:if test="${fleetVoyage.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-voyage.fleet-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(fleetVoyage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${fleetVoyage.voyageNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(fleetVoyage.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${fleetVoyage.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-voyage.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVoyage.voyageNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVoyage.voyageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetVoyage.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-voyage.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVoyage.voyageNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVoyage.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-voyage.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVoyage.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-voyage.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetVoyage.reserveAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVoyage.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetVoyage.perilCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVoyage.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetVoyage.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-voyage.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVoyage.voyageNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(fleetVoyage.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(fleetVoyage.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetVoyage.voyageNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVoyage.voyageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetVoyage.grossAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVoyage.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(fleetVoyage.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageNo">Voyage no</label>
    <input type="text" id="voyageNo" name="voyageNo" value="${fn:escapeXml(fleetVoyage.voyageNo)}" />
    <span class="hint"><fmt:message key="hint.voyage-no" /></span>
  </div>
  <c:if test="${fleetVoyage.voyageNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVoyage.voyageNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVoyage.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-voyage.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(fleetVoyage.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${fleetVoyage.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-voyage.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageNo">Voyage no</label>
    <input type="text" id="voyageNo" name="voyageNo" value="${fn:escapeXml(fleetVoyage.voyageNo)}" />
    <span class="hint"><fmt:message key="hint.voyage-no" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetVoyage.reserveAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVoyage.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(fleetVoyage.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${fleetVoyage.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-voyage.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetVoyage.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetVoyage.perilCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetVoyage.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(fleetVoyage.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${fleetVoyage.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-voyage.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetVoyage.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-voyage.reserve-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
