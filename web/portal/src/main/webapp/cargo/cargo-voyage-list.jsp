<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-voyage-list: cargo voyage for the monthly bordereau --%>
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
  <c:if test="${cargoVoyage.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-voyage.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(cargoVoyage.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoVoyage.settlementDate == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoVoyage.createdTs == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoVoyage.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-voyage.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-voyage.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(cargoVoyage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoVoyage.remarks == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoVoyage.sumInsured == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoVoyage.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-voyage.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoVoyage.createdBy == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(cargoVoyage.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
