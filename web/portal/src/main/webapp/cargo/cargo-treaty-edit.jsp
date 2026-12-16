<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-treaty-edit: cargo treaty for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Treaty" />
</jsp:include>
<div class="qnm-page qnm-cargo-treaty">
  <h1>Cargo Treaty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Treaty no</th>
      <th>Cargo ref</th>
      <th>Created ts</th>
      <th>Effective date</th>
      <th>Voyage ref</th>
      <th>Currency code</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoTreatyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.treatyNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoTreaty.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoTreaty.ratePct == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTreaty.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoTreaty.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(cargoTreaty.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(cargoTreaty.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(cargoTreaty.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoTreaty.ratePct == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTreaty.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoTreaty.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-treaty.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoTreaty.cargoRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTreaty.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoTreaty.cargoRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-treaty.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoTreaty.cargoRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTreaty.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoTreaty.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${cargoTreaty.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-treaty.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoTreaty.updatedTs == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTreaty.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoTreaty.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-treaty.currency-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
