<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-cession-summary: inland cession before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Cession" />
</jsp:include>
<div class="qnm-page qnm-inland-cession">
  <h1>Inland Cession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cession no</th>
      <th>Inland ref</th>
      <th>Port of discharge</th>
      <th>Status code</th>
      <th>Effective date</th>
      <th>Cancelled flag</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandCessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cessionNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandCession.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${inlandCession.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-cession.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCession.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-cession.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(inlandCession.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${inlandCession.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-cession.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCession.cancelledFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCession.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(inlandCession.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${inlandCession.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-cession.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(inlandCession.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(inlandCession.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(inlandCession.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(inlandCession.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${inlandCession.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-cession.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCession.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-cession.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCession.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-cession.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cessionNo">Cession no</label>
    <input type="text" id="cessionNo" name="cessionNo" value="${fn:escapeXml(inlandCession.cessionNo)}" />
    <span class="hint"><fmt:message key="hint.cession-no" /></span>
  </div>
  <c:if test="${inlandCession.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-cession.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCession.effectiveDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCession.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCession.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-cession.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCession.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-cession.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandCession.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${inlandCession.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-cession.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCession.cessionNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-cession.cession-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
