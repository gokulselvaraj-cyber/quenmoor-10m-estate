<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-treaty-list: cargo treaty for the quarter-end accrual --%>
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
  <c:choose>
    <c:when test="${cargoTreaty.createdTs == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTreaty.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(cargoTreaty.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoTreaty.currencyCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTreaty.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoTreaty.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-treaty.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(cargoTreaty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${cargoTreaty.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-treaty.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${cargoTreaty.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-treaty.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoTreaty.reserveAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTreaty.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoTreaty.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-treaty.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(cargoTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoTreaty.voyageRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTreaty.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(cargoTreaty.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoTreaty.ratePct == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTreaty.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoTreaty.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-treaty.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoTreaty.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoTreaty.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-treaty.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoTreaty.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${cargoTreaty.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-treaty.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoTreaty.voyageRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTreaty.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(cargoTreaty.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${cargoTreaty.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-treaty.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(cargoTreaty.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${cargoTreaty.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-treaty.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(cargoTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:if test="${cargoTreaty.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-treaty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoTreaty.ratePct == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTreaty.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoTreaty.ratePct == 'A'}">
      <span class="badge badge-ok">Referred</span>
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
  <c:choose>
    <c:when test="${cargoTreaty.treatyNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoTreaty.treatyNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
