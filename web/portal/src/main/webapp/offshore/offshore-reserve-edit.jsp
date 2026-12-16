<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-reserve-edit: offshore reserve before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Reserve" />
</jsp:include>
<div class="qnm-page qnm-offshore-reserve">
  <h1>Offshore Reserve</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reserve no</th>
      <th>Offshore ref</th>
      <th>Deductible amount</th>
      <th>Rate pct</th>
      <th>Contact email</th>
      <th>Surveyor ref</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreReserveList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reserveNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreReserve.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-reserve.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreReserve.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:if test="${offshoreReserve.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-reserve.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReserve.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-reserve.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(offshoreReserve.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreReserve.createdTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReserve.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreReserve.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreReserve.brokerRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReserve.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReserve.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-reserve.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReserve.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-reserve.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReserve.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-reserve.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreReserve.offshoreRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReserve.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreReserve.brokerRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReserve.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreReserve.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-reserve.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreReserve.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-reserve.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(offshoreReserve.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreReserve.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreReserve.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
