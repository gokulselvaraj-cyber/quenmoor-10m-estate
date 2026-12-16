<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-peril-edit: liability peril when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Peril" />
</jsp:include>
<div class="qnm-page qnm-liability-peril">
  <h1>Liability Peril</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Peril no</th>
      <th>Liability ref</th>
      <th>Treaty ref</th>
      <th>Contact email</th>
      <th>Remarks</th>
      <th>Priority</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityPerilList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.perilNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityPeril.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-peril.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPeril.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-peril.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityPeril.priority == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPeril.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityPeril.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-peril.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPeril.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-peril.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPeril.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-peril.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityPeril.insuredName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPeril.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(liabilityPeril.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(liabilityPeril.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(liabilityPeril.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${liabilityPeril.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-peril.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPeril.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-peril.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityPeril.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${liabilityPeril.liabilityRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-peril.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(liabilityPeril.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityPeril.contactEmail == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPeril.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityPeril.remarks == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPeril.remarks}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
