<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-hull-cancellation-list: emea hull cancellation for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Hull Cancellation" />
</jsp:include>
<div class="qnm-page qnm-emea-hull-cancellation">
  <h1>Emea Hull Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Hull ref</th>
      <th>Updated ts</th>
      <th>Peril code</th>
      <th>Status code</th>
      <th>Gross weight kg</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaHullCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaHullCancellation.hullRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullCancellation.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaHullCancellation.ratePct == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullCancellation.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancellationNo">Cancellation no</label>
    <input type="text" id="cancellationNo" name="cancellationNo" value="${fn:escapeXml(emeaHullCancellation.cancellationNo)}" />
    <span class="hint"><fmt:message key="hint.cancellation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaHullCancellation.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullCancellation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancellationNo">Cancellation no</label>
    <input type="text" id="cancellationNo" name="cancellationNo" value="${fn:escapeXml(emeaHullCancellation.cancellationNo)}" />
    <span class="hint"><fmt:message key="hint.cancellation-no" /></span>
  </div>
  <c:if test="${emeaHullCancellation.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-cancellation.hull-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullCancellation.grossAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullCancellation.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullCancellation.cancellationNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullCancellation.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-cancellation.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullCancellation.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-cancellation.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullCancellation.containerCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullCancellation.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullCancellation.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-cancellation.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullCancellation.cargoClass == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullCancellation.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaHullCancellation.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaHullCancellation.countryCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullCancellation.countryCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
