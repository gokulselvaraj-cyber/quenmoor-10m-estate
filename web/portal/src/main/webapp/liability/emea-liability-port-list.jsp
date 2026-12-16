<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-liability-port-list: emea liability port so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Liability Port" />
</jsp:include>
<div class="qnm-page qnm-emea-liability-port">
  <h1>Emea Liability Port</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Port no</th>
      <th>Liability ref</th>
      <th>Deductible amount</th>
      <th>Contact email</th>
      <th>Peril code</th>
      <th>Cancelled flag</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaLiabilityPortList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.portNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(emeaLiabilityPort.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilityPort.priority == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityPort.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(emeaLiabilityPort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
  <c:if test="${emeaLiabilityPort.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-port.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPort.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-port.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaLiabilityPort.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilityPort.portNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityPort.portNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityPort.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-port.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPort.portNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-port.port-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPort.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-port.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPort.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-port.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPort.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-port.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(emeaLiabilityPort.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${emeaLiabilityPort.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-port.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityPort.statusCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityPort.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaLiabilityPort.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityPort.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaLiabilityPort.portNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityPort.portNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityPort.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-port.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(emeaLiabilityPort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaLiabilityPort.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaLiabilityPort.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-port.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPort.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-port.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPort.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-port.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityPort.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-port.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityPort.cancelledFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityPort.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(emeaLiabilityPort.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilityPort.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityPort.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
