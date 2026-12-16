<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-document-search: liability document for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Document" />
</jsp:include>
<div class="qnm-page qnm-liability-document">
  <h1>Liability Document</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Document no</th>
      <th>Liability ref</th>
      <th>Reserve amount</th>
      <th>Port of loading</th>
      <th>Treaty ref</th>
      <th>Country code</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityDocumentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.documentNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityDocument.approvedFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityDocument.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityDocument.remarks == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityDocument.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityDocument.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-document.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityDocument.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-document.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityDocument.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${liabilityDocument.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-document.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityDocument.approvedFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityDocument.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityDocument.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-document.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(liabilityDocument.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${liabilityDocument.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-document.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityDocument.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-document.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(liabilityDocument.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityDocument.liabilityRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityDocument.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityDocument.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-document.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityDocument.portOfLoading == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityDocument.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(liabilityDocument.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${liabilityDocument.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-document.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityDocument.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-document.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityDocument.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-document.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityDocument.documentNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-document.document-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityDocument.documentNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-document.document-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
