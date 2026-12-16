<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-premium-search: cargo premium when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Premium" />
</jsp:include>
<div class="qnm-page qnm-cargo-premium">
  <h1>Cargo Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Cargo ref</th>
      <th>Created ts</th>
      <th>Priority</th>
      <th>Line count</th>
      <th>Port of discharge</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoPremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="premiumNo">Premium no</label>
    <input type="text" id="premiumNo" name="premiumNo" value="${fn:escapeXml(cargoPremium.premiumNo)}" />
    <span class="hint"><fmt:message key="hint.premium-no" /></span>
  </div>
  <c:if test="${cargoPremium.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-premium.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPremium.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-premium.priority.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPremium.premiumNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-premium.premium-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(cargoPremium.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${cargoPremium.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-premium.priority.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPremium.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-premium.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPremium.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-premium.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoPremium.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPremium.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
