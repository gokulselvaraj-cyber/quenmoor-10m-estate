<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-premium-edit: cargo premium before it reaches the ledger --%>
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
  <c:choose>
    <c:when test="${cargoPremium.cargoRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPremium.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(cargoPremium.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoPremium.createdTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPremium.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoPremium.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-premium.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(cargoPremium.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${cargoPremium.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-premium.cargo-ref.notice" />
    </div>
  </c:if>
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
  <c:if test="${cargoPremium.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-premium.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoPremium.quantity == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPremium.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoPremium.surveyorRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPremium.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(cargoPremium.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoPremium.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${cargoPremium.premiumNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-premium.premium-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(cargoPremium.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${cargoPremium.cargoRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-premium.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPremium.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-premium.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoPremium.createdTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPremium.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(cargoPremium.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${cargoPremium.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-premium.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoPremium.sumInsured == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoPremium.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(cargoPremium.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${cargoPremium.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-premium.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(cargoPremium.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${cargoPremium.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-premium.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPremium.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-premium.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPremium.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-premium.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${cargoPremium.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-premium.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(cargoPremium.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
