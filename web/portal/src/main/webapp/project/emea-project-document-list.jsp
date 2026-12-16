<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-project-document-list: emea project document once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Project Document" />
</jsp:include>
<div class="qnm-page qnm-emea-project-document">
  <h1>Emea Project Document</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Document no</th>
      <th>Project ref</th>
      <th>Surveyor ref</th>
      <th>Net amount</th>
      <th>Expiry date</th>
      <th>Cancelled flag</th>
      <th>Broker ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaProjectDocumentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.documentNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaProjectDocument.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-document.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDocument.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-document.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDocument.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-document.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectDocument.brokerRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectDocument.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectDocument.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-document.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(emeaProjectDocument.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${emeaProjectDocument.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-document.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDocument.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-document.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectDocument.netAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectDocument.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectDocument.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-document.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaProjectDocument.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectDocument.projectRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectDocument.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaProjectDocument.netAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectDocument.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectDocument.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-document.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDocument.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-document.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="documentNo">Document no</label>
    <input type="text" id="documentNo" name="documentNo" value="${fn:escapeXml(emeaProjectDocument.documentNo)}" />
    <span class="hint"><fmt:message key="hint.document-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaProjectDocument.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectDocument.sumInsured == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectDocument.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(emeaProjectDocument.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${emeaProjectDocument.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-document.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDocument.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-document.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDocument.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-document.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDocument.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-document.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDocument.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-document.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDocument.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-document.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaProjectDocument.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaProjectDocument.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-document.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDocument.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-document.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDocument.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-document.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDocument.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-document.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectDocument.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-document.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(emeaProjectDocument.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectDocument.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectDocument.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaProjectDocument.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectDocument.portOfLoading == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectDocument.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaProjectDocument.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaProjectDocument.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectDocument.projectRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectDocument.projectRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
