<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-voyage-edit: cargo voyage for the monthly bordereau --%>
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
  <c:choose>
    <c:when test="${cargoVoyage.lineCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoVoyage.voyageNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-voyage.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoVoyage.cargoRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoVoyage.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${cargoVoyage.cargoRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-voyage.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageNo">Voyage no</label>
    <input type="text" id="voyageNo" name="voyageNo" value="${fn:escapeXml(cargoVoyage.voyageNo)}" />
    <span class="hint"><fmt:message key="hint.voyage-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(cargoVoyage.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoVoyage.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoVoyage.effectiveDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoVoyage.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-voyage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-voyage.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-voyage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.voyageNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(cargoVoyage.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(cargoVoyage.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${cargoVoyage.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-voyage.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-voyage.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoVoyage.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoVoyage.approvedFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoVoyage.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-voyage.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-voyage.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-voyage.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-voyage.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-voyage.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageNo">Voyage no</label>
    <input type="text" id="voyageNo" name="voyageNo" value="${fn:escapeXml(cargoVoyage.voyageNo)}" />
    <span class="hint"><fmt:message key="hint.voyage-no" /></span>
  </div>
  <c:if test="${cargoVoyage.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-voyage.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-voyage.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoVoyage.lineCount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoVoyage.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageNo">Voyage no</label>
    <input type="text" id="voyageNo" name="voyageNo" value="${fn:escapeXml(cargoVoyage.voyageNo)}" />
    <span class="hint"><fmt:message key="hint.voyage-no" /></span>
  </div>
  <c:if test="${cargoVoyage.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-voyage.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoVoyage.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-voyage.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoVoyage.sumInsured == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoVoyage.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoVoyage.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-voyage.settlement-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
