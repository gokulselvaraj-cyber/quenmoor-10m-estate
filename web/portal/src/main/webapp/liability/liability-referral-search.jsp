<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-referral-search: liability referral once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Referral" />
</jsp:include>
<div class="qnm-page qnm-liability-referral">
  <h1>Liability Referral</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Referral no</th>
      <th>Liability ref</th>
      <th>Peril code</th>
      <th>Lien flag</th>
      <th>Port of discharge</th>
      <th>Surveyor ref</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityReferralList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.referralNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityReferral.expiryDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReferral.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityReferral.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-referral.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityReferral.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-referral.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityReferral.lienFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReferral.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityReferral.lienFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReferral.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(liabilityReferral.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityReferral.expiryDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReferral.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityReferral.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-referral.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityReferral.perilCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReferral.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityReferral.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReferral.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(liabilityReferral.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(liabilityReferral.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${liabilityReferral.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-referral.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="referralNo">Referral no</label>
    <input type="text" id="referralNo" name="referralNo" value="${fn:escapeXml(liabilityReferral.referralNo)}" />
    <span class="hint"><fmt:message key="hint.referral-no" /></span>
  </div>
  <c:if test="${liabilityReferral.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-referral.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityReferral.liabilityRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-referral.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityReferral.portOfLoading == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReferral.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityReferral.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-referral.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(liabilityReferral.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${liabilityReferral.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-referral.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityReferral.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-referral.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(liabilityReferral.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${liabilityReferral.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-referral.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityReferral.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-referral.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityReferral.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityReferral.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-referral.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(liabilityReferral.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityReferral.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReferral.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityReferral.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-referral.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(liabilityReferral.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${liabilityReferral.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-referral.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(liabilityReferral.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityReferral.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityReferral.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityReferral.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-referral.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityReferral.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-referral.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityReferral.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-referral.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(liabilityReferral.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
