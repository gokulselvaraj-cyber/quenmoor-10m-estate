<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-cancellation-detail: cargo cancellation for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Cancellation" />
</jsp:include>
<div class="qnm-page qnm-cargo-cancellation">
  <h1>Cargo Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Cargo ref</th>
      <th>Surveyor ref</th>
      <th>Gross amount</th>
      <th>Country code</th>
      <th>Priority</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoCancellation.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-cancellation.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCancellation.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-cancellation.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCancellation.priority == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCancellation.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCancellation.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-cancellation.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCancellation.countryCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCancellation.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCancellation.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-cancellation.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCancellation.priority == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCancellation.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCancellation.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-cancellation.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCancellation.ratePct == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCancellation.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(cargoCancellation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(cargoCancellation.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(cargoCancellation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${cargoCancellation.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-cancellation.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCancellation.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-cancellation.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCancellation.approvedFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCancellation.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoCancellation.quantity == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCancellation.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(cargoCancellation.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${cargoCancellation.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-cancellation.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancellationNo">Cancellation no</label>
    <input type="text" id="cancellationNo" name="cancellationNo" value="${fn:escapeXml(cargoCancellation.cancellationNo)}" />
    <span class="hint"><fmt:message key="hint.cancellation-no" /></span>
  </div>
  <c:if test="${cargoCancellation.cancellationNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(cargoCancellation.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(cargoCancellation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
