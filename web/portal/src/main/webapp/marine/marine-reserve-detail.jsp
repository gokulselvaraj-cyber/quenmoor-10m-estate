<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-reserve-detail: marine reserve for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Reserve" />
</jsp:include>
<div class="qnm-page qnm-marine-reserve">
  <h1>Marine Reserve</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reserve no</th>
      <th>Marine ref</th>
      <th>Vessel name</th>
      <th>Status code</th>
      <th>Reserve amount</th>
      <th>Treaty ref</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineReserveList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reserveNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineReserve.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(marineReserve.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(marineReserve.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${marineReserve.reserveAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReserve.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineReserve.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(marineReserve.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineReserve.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineReserve.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(marineReserve.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${marineReserve.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-reserve.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${marineReserve.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-reserve.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${marineReserve.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-reserve.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(marineReserve.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(marineReserve.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${marineReserve.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-reserve.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineReserve.ratePct == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReserve.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineReserve.reserveAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReserve.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveNo">Reserve no</label>
    <input type="text" id="reserveNo" name="reserveNo" value="${fn:escapeXml(marineReserve.reserveNo)}" />
    <span class="hint"><fmt:message key="hint.reserve-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveNo">Reserve no</label>
    <input type="text" id="reserveNo" name="reserveNo" value="${fn:escapeXml(marineReserve.reserveNo)}" />
    <span class="hint"><fmt:message key="hint.reserve-no" /></span>
  </div>
  <c:if test="${marineReserve.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-reserve.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marineReserve.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-reserve.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${marineReserve.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-reserve.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineReserve.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-reserve.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineReserve.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-reserve.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(marineReserve.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${marineReserve.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReserve.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReserve.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-reserve.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineReserve.reserveAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReserve.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineReserve.statusCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReserve.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineReserve.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReserve.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReserve.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-reserve.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineReserve.lienFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReserve.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineReserve.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-reserve.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(marineReserve.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${marineReserve.marineRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineReserve.marineRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
