<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-voyage-detail: cargo voyage for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Voyage" />
</jsp:include>
<div class="qnm-page qnm-cargo-voyage">
  <h1>Cargo Voyage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Voyage no</th>
      <th>Cargo ref</th>
      <th>Created by</th>
      <th>Approved flag</th>
      <th>Sum insured</th>
      <th>Line count</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoVoyageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.voyageNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(cargoVoyage.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoVoyage.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${cargoVoyage.voyageNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoVoyage.approvedFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoVoyage.createdTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoVoyage.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-voyage.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-voyage.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-voyage.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-voyage.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-voyage.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoVoyage.lineCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoVoyage.createdTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoVoyage.sumInsured == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoVoyage.approvedFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoVoyage.perilCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoVoyage.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-voyage.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-voyage.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoVoyage.effectiveDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(cargoVoyage.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(cargoVoyage.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
