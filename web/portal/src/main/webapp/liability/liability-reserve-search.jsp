<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-reserve-search: liability reserve after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Reserve" />
</jsp:include>
<div class="qnm-page qnm-liability-reserve">
  <h1>Liability Reserve</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reserve no</th>
      <th>Liability ref</th>
      <th>Net amount</th>
      <th>Remarks</th>
      <th>Gross amount</th>
      <th>Peril code</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityReserveList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reserveNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityReserve.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-reserve.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(liabilityReserve.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityReserve.netAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReserve.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityReserve.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-reserve.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityReserve.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-reserve.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityReserve.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityReserve.reserveNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityReserve.reserveNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityReserve.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-reserve.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityReserve.approvedFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReserve.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityReserve.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-reserve.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityReserve.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(liabilityReserve.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${liabilityReserve.reserveNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(liabilityReserve.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityReserve.reserveNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReserve.reserveNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityReserve.remarks == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReserve.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityReserve.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-reserve.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(liabilityReserve.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${liabilityReserve.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-reserve.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityReserve.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-reserve.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityReserve.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(liabilityReserve.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityReserve.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityReserve.reserveNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityReserve.liabilityRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-reserve.liability-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
